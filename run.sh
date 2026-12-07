#!/bin/sh
# SPDX-License-Identifier: BSD-2-Clause
# run.sh - boot out/<arch> in QEMU on the serial console.  Extra arguments go to QEMU.
# QEMU exits when the guest reboots (-no-reboot): 'exit' in the shell, or Ctrl-A X.
# Usage: ./run.sh [--arch ARCH] [--iso] [--efi] [--vga|--no-vga] [--xdm] [--startx[=URL]] [--no-devices] [--disk] [--firmware] [--nolibc] [--selfhost [--auto]] [--install] [qemu args...]
#        ./run.sh --list
#   --arch    x86_64 or i386 (also ARCH in the environment).  Without it, run.sh looks at what
#             is in place in out/<arch>/ (the ISO, or the kernel and the initramfs image a
#             form needs): on a terminal it offers a numbered menu of every bootable form of
#             every architecture (of the given form only, with --nolibc/--selfhost/--iso),
#             otherwise it takes the one architecture that has the form (x86_64 when both do).
#             Whatever is chosen, a missing file is named, with the command that builds it,
#             before QEMU starts.
#   --list    print that table (ok / missing files) and exit
#   --disk    boot the permanent test disk (TESTDISK below) when it holds an installed
#             Autarkeia OS (a GPT partition named "autarkeia", from the installer run on it), as
#             a PC does after the installation: its GRUB, its default entry (the graphical
#             login), the window open when there is a display, the other devices as usual, on
#             qemu-system-x86_64 whatever its architecture.  The menu above offers it as its
#             last entry when the disk holds one (not with --no-devices or another form);
#             --list says whether it does
#   --iso     boot the ISO from boot/mkiso.sh instead of -kernel/-initrd; implies --vga when a
#             display is available ($DISPLAY or $WAYLAND_DISPLAY), since the ISO's default menu
#             entry boots into the graphical mode on the screen (the X server and links)
#   --efi     boot with the OVMF UEFI firmware (needs 128M; GRUB's EFI image does not fit in 64M)
#             on QEMU's q35 machine (the CD on AHCI), unless the QEMU arguments name a -machine
#   --vga     open QEMU's display window (standard VGA with EDID) for the VGA/framebuffer
#             console and keyboard; the serial console stays on this terminal
#   --no-vga  headless (-nographic) even with --iso
#   --xdm     the graphical login from the start: /init runs xdm, which starts TinyX's Xfbdev
#             on tty5, shows its greeter (with the helper text that lists the accounts and
#             their passwords: ada/lovelace, grace/hopper, dennis/ritchie) and runs the JWM window
#             manager and its desktop (no program opened) as the session of whoever logs in (kernel command line tcc.xdm; userland/xdm/).
#             The ISO's default menu entry is this mode, so --iso needs no --xdm
#   --startx  the graphical mode without a login: /init runs startx as the console user
#             (TinyX's Xfbdev, the JWM window manager and its desktop, userland/startx.c;
#             --startx=URL also opens that page in links -g); kernel command line tcc.startx[=URL], direct boot only (the ISO has it as
#             its second entry, without a URL).  Both imply --vga when a display is available
#   --no-devices  only the serial ports and the VGA: without the emulated devices that the
#             drivers of kernels/linux/drivers.config handle, which are attached by default:
#             an e1000 Ethernet card on QEMU's user-mode network (DHCP, NAT to the host;
#             10.0.2.2 is the host), an Intel HD Audio card with a codec (duplex), an xHCI USB
#             controller with a USB tablet and a USB stick (USBSTICK below), the permanent
#             10 GB hard disk for tests (TESTDISK below), and the standard
#             VGA with an EDID that names RES as the preferred mode, which the bochs-drm
#             driver sets (so the direct boot gets a framebuffer console too); the PS/2 mouse
#             is always there.  The guest's devices-test checks all of them (scripts/devices-test.sh)
#   --nolibc  use the libc-free smoke-test image (banner, reboot, exit in ~2 s)
#   --selfhost  the self-hosting image (initramfs-selfhost.cpio from scripts/build.sh selfhost:
#             the busybox image plus the kernel, tcc, tld and make sources and the toolchain to
#             rebuild them inside, see userland/selfhost/README): 1 GB of RAM, and the second
#             serial port (ttyS1) captured to out/<arch>/selfhost/ttyS1.bin, where the guest's
#             "send-file" puts files (scripts/recv-file.sh cuts them out).  With --iso the ISO's
#             self-hosting menu entry is selected.
#   --auto    with --selfhost: the guest runs build-kernel and send-file by itself and shuts
#             down (kernel command line tcc.selfhost=auto; --auto=all also rebuilds the
#             toolchain first and uses it; --auto=test rebuilds the toolchain and runs tcc's
#             test suite on it, no kernel: the logs come back); scripts/selfhost-test.sh
#             drives the first two
#   --install the ISO's installer entry ("Install Autarkeia OS to a hard disk", implies --iso)
#             with a target disk attached: out/<arch>/install/disk.img, sparse, INSTALL_DISK
#             in size (default 16G; made when missing, kept afterwards); the installer asks on
#             the serial console.  Boot the result afterwards with
#             qemu-system-x86_64 -m 512 -drive file=out/<arch>/install/disk.img,format=raw
#             (docs/INSTALLER.md; tests/installer/ has the automatic runs)
#   --firmware  the direct boot of the busybox image with out/<arch>/firmware.cpio.gz appended
#             to the initrd (scripts/build.sh firmware: the firmware files of the kernel's
#             drivers in /lib/firmware, 320 MB; MEM 1G; the ISO has them on the medium); QEMU
#             emulates none of those cards, but cfg80211 loads its regulatory.db from there
#   --        end of run.sh's options; everything after it goes to QEMU as it is
#   -h, --help  this text
# Env: ARCH (x86_64, i386; see --arch), OUT, MEM (384M for the console; 640M with --xdm,
# --startx and --iso: the busybox image unpacks to about 100 MB of ramfs, the x86_64 kernel
# with the GPU drivers takes 60 MB of code (2026-11-17: 256M left 59 MB available), and the
# graphical session needs the rest, 256M ran out of memory when links rescaled a photograph
# during a window resize, 2026-11-17; 128M panicked at boot since the file manager,
# 2026-11-03; 1G with --firmware, 1536M with
# --selfhost: the x86_64 guest's link of vmlinux was OOM-killed at 1G on 2026-11-18, ld
# alone takes 677 MB next to the 205 MB of ramfs), BUILD_DISK (--selfhost: the size of the sparse build disk image
# out/<arch>/selfhost/build.img, made fresh for every boot, default 8G; BUILD_DISK=0 or empty:
# none, the build stays in a tmpfs in RAM), KERNEL (a bzImage to boot instead of
# out/<arch>/bzImage, e.g. the one built inside the guest), SMP (virtual CPUs; default: the
# host's, at most 8 = CONFIG_NR_CPUS), KVM (0: no hardware virtualization; default: KVM with the
# host's CPU model when /dev/kvm is writable, else TCG), RES (screen resolution for QEMU's display, default
# 1024x768 = XGA: the preferred mode of the VGA's EDID, which the kernel's bochs-drm driver
# sets, and for the ISO also GRUB's gfxpayload through an SMBIOS OEM string; vga= is not
# passed, the display driver sets the mode; RES= (empty) leaves the EDID and GRUB to their
# defaults), APPEND (extra kernel command line parameters for the direct boot, e.g.
# tcc.devtest), AUDIO (QEMU audio backend of the sound card: none, the default, plays into
# the void; pa, pipewire, alsa, sdl play on the host), USBSTICK (disk image attached as the
# USB stick: out/<arch>/usbstick.img by default, created empty with 16 MB when missing;
# USBSTICK= attaches none), TESTDISK (the permanent hard disk for tests, attached to every boot
# except with --no-devices: disks/testdisk.img by default, one for both architectures, a SATA disk
# on an AHCI controller of its own, model "AUTARKEIA TEST" in the guest's
# /sys/block/sdX/device/model; created empty and sparse with TESTDISK_SIZE (default 10G, which
# autarkeia-install accepts) when missing; outside build/ and out/, so a build or ./build.sh
# --clean leaves it, clean.sh removes it only when its item test-disk is chosen (not with
# "all"), and what the guest writes stays for the next boot; while another run.sh holds it, a
# boot gets it with snapshot=on, its writes not kept; TESTDISK= attaches none), OVMF (firmware
# path), TIMEOUT (seconds; default none on a terminal, 30 when stdin is not a tty; 0 = none)
ROOT=$(cd "$(dirname "$0")" && pwd)
. "$ROOT/scripts/lib.sh"
iso= efi= vga= selfhost= auto= form=shell list= devices=1 startx= xdm= firmware= disk= diskboot=
while [ $# -gt 0 ]; do
    case $1 in
        --arch) ARCH=$2; shift 2;; --arch=*) ARCH=${1#--arch=}; shift;;
        -h|--help) usage;;
        --list) list=1; shift;;
        --iso) iso=1; form=iso; shift;; --efi) efi=1; shift;; --vga) vga=1; shift;; --no-vga) vga=0; shift;;
        --no-devices) devices=; shift;;
        --disk) disk=1; shift;;
        --firmware) firmware=1; shift;;
        --startx) startx=tcc.startx; shift;; --startx=*) startx=tcc.startx=${1#--startx=}; shift;;
        --xdm) xdm=tcc.xdm; shift;;
        --nolibc) form=nolibc; shift;;
        --selfhost) selfhost=1; form=selfhost; shift;;
        --install) install=1; iso=1; form=iso; shift;;
        --auto) auto=auto; shift;; --auto=*) auto=${1#--auto=}; shift;;
        --) shift; break;; *) break;;
    esac
done
[ -z "$auto" ] || [ -n "$selfhost" ] || die "--auto needs --selfhost"
# the ISO's default menu entry is the graphical login already and startx its second entry
# (boot/mkiso.sh); the ISO's command line is GRUB's, so neither can be changed from here
[ -z "$xdm" ] || [ -z "$iso" ] || xdm=
[ "$startx" != tcc.startx ] || [ -z "$iso" ] || startx=
[ -z "$startx" ] || [ -z "$iso" ] || die "--startx=URL goes with the direct boot only; the ISO's menu has the graphical login and startx (without a page)"
[ -z "$xdm" ] || [ -z "$startx" ] || die "--xdm and --startx exclude each other"
# the installed system on the test disk (--disk; the menu's last entry)
disk_ok() {
    [ -n "$devices" ] && [ "$form" = shell ] && [ -z "$iso$selfhost$startx$xdm$firmware" ] && [ -z "$KERNEL$APPEND" ] \
        && [ -n "${TESTDISK-$ROOT/disks/testdisk.img}" ] && [ -f "${TESTDISK-$ROOT/disks/testdisk.img}" ] \
        && have sfdisk && sfdisk -d "${TESTDISK-$ROOT/disks/testdisk.img}" 2>/dev/null | grep -q 'name="autarkeia"'
}
DISKDESC="the installed system on the test disk (--disk)"
if [ -n "$disk" ]; then
    [ -n "$devices" ] || die "--disk boots the test disk, which --no-devices leaves out"
    [ "$form" = shell ] && [ -z "$iso$selfhost$startx$xdm$firmware" ] || die "--disk boots the installed system; it goes with no other form or mode"
    disk_ok || die "${TESTDISK-$ROOT/disks/testdisk.img} holds no installed Autarkeia OS (install onto it from the live system's desktop or menu first)"
    diskboot=1; ARCH=${ARCH:-x86_64}
fi
# What a boot needs from out/<arch>/: the ISO, or the kernel (KERNEL overrides) and the
# initramfs image of the form.  The table of what is in place drives --list, the menu and
# the final check, so a missing file is named before QEMU starts.
ARCHES="x86_64 i386"; FORMS="shell nolibc selfhost iso"
needs() { # needs ARCH FORM: the files, one per line
    case $2 in
        iso) echo "$OUT/$1/autarkeia-$1.iso";;
        *) echo "${KERNEL:-$OUT/$1/bzImage}"
           case $2 in nolibc) echo "$OUT/$1/initramfs-nolibc.cpio";; selfhost) echo "$OUT/$1/initramfs-selfhost.cpio";; *) echo "$OUT/$1/initramfs.cpio.gz";; esac;;
    esac
}
missing() { for f in $(needs "$1" "$2"); do [ -f "$f" ] || echo "$f"; done; }
describe() { # describe ARCH FORM
    case $2 in
        shell) echo "$1: busybox shell with tcc";; nolibc) echo "$1: libc-free smoke test (--nolibc)";;
        selfhost) echo "$1: the self-hosting image, 1 GB (--selfhost)";; iso) echo "$1: the ISO, GRUB menu (--iso)";;
    esac
}
howto() { # howto ARCH FORM: what builds the missing files
    ao=; [ "$1" = x86_64 ] || ao=" --arch $1"
    case $2 in
        iso) echo "./build.sh$ao --output iso  (or scripts/build.sh$ao iso)";;
        selfhost) echo "./build.sh$ao --selfhost  (or scripts/build.sh$ao selfhost)";;
        *) echo "./build.sh$ao  (or scripts/build.sh$ao all)";;
    esac
}
if [ -n "$list" ]; then
    echo "boot targets in $OUT (./run.sh --arch ARCH [--nolibc|--selfhost|--iso]):"
    for a in $ARCHES; do for f in $FORMS; do
        m=$(missing $a $f)
        if [ -z "$m" ]; then printf '  %-50s ok
' "$(describe $a $f)"
        else printf '  %-50s missing: %s
' "$(describe $a $f)" "$(echo "$m" | sed "s|^$OUT/||" | tr '\n' ' ')"; fi
    done; done
    if disk_ok; then printf '  %-50s ok\n' "$DISKDESC"
    else printf '  %-50s none (no installed system on %s)\n' "$DISKDESC" "${TESTDISK-$ROOT/disks/testdisk.img}"; fi
    exit 0
fi
# The architecture: --arch or ARCH; else, on a terminal, a menu of every form that is in place
# (of the chosen form when --nolibc/--selfhost/--iso was given); else the one architecture
# that has the form, x86_64 when both do.
if [ -z "$ARCH" ]; then
    case $form in shell) forms=$FORMS;; *) forms=$form;; esac
    n=0; targets=        # "arch:form" entries; "$@" stays what goes to QEMU
    for a in $ARCHES; do for f in $forms; do [ -n "$(missing $a $f)" ] || { n=$((n + 1)); targets="$targets $a:$f"; }; done; done
    # the installed system on the test disk: the menu's last entry
    dn=0; ! disk_ok || dn=1
    [ $n -gt 0 ] || [ $dn = 1 ] || die "nothing of that kind is built in $OUT: $(howto x86_64 $form); ./run.sh --list shows what is there"
    if [ -t 0 ] && [ -t 1 ] && [ $((n + dn)) -gt 1 ]; then
        [ $dn = 0 ] || targets="$targets disk:disk"
        n=$((n + dn))
        while :; do
            echo "What to boot (in place in $OUT):"; i=0
            for t in $targets; do i=$((i + 1))
                if [ "$t" = disk:disk ]; then echo "  $i) $DISKDESC"; else echo "  $i) $(describe "${t%%:*}" "${t#*:}")"; fi
            done
            printf '  1-%s [1]: ' $n; read -r r; [ -n "$r" ] || r=1
            case $r in *[!0-9]*|'') ;; *) [ "$r" -lt 1 ] || [ "$r" -gt $n ] || break;; esac
            echo "  '$r' is not one of the choices" >&2
        done
        i=0; for t in $targets; do i=$((i + 1)); [ "$i" != "$r" ] || break; done
        if [ "$t" = disk:disk ]; then diskboot=1; ARCH=x86_64
        else
            ARCH=${t%%:*}; form=${t#*:}
            case $form in iso) iso=1;; selfhost) selfhost=1;; esac
        fi
    elif [ $n = 0 ]; then
        diskboot=1; ARCH=x86_64          # nothing built: the test disk's system is all there is
    else
        t=${targets# }; t=${t%% *}; ARCH=${t%%:*}
        case " $targets " in *" x86_64:"*) ARCH=x86_64;; esac
        [ "$ARCH" = x86_64 ] || echo "   the $ARCH system (the only one built; --arch chooses, --list lists)" >&2
    fi
fi
case $ARCH in x86_64|i386) ;; *) die "--arch $ARCH: x86_64 or i386";; esac
m=; [ -n "$diskboot" ] || m=$(missing "$ARCH" "$form")
[ -z "$m" ] || die "not in place for '$(describe "$ARCH" "$form")': $(echo "$m" | tr '\n' ' ')-- build it with $(howto "$ARCH" "$form"); ./run.sh --list shows what is there"
O=$OUT/$ARCH
case $form in nolibc) initrd=$O/initramfs-nolibc.cpio;; selfhost) initrd=$O/initramfs-selfhost.cpio;; *) initrd=$O/initramfs.cpio.gz;; esac
case $ARCH in x86_64) QEMU=qemu-system-x86_64;; i386) QEMU=qemu-system-i386;; *) die "ARCH=$ARCH: no QEMU setup";; esac
# an installed system of either architecture runs on the 64-bit machine
[ -z "$diskboot" ] || QEMU=qemu-system-x86_64
need_reset; need_qemu "$( [ -n "$diskboot" ] && echo x86_64 || echo "$ARCH")"; need_done
if [ -z "$TIMEOUT" ]; then if [ -t 0 ]; then TIMEOUT=0; else TIMEOUT=30; fi; fi
[ "$TIMEOUT" = 0 ] && TIMEOUT= || TIMEOUT="timeout $TIMEOUT"
# the graphical system (the ISO's default entry is the graphical login): 512 MB.  The image's
# ramfs root holds about 97 MB that cannot be paged out, and the X server, the desktop and a
# browser rescaling a 1920x1200 photograph on every step of a window resize need most of the
# rest: on 256 MB the OOM killer ended links or the whole session (2026-11-17)
# the firmware image (--firmware) unpacks to about 320 MB more of ramfs (Wi-Fi, GPUs, sound),
# and its 123 MB packed are held until the unpacking is done: 512 MB ran out of memory in
# populate_rootfs (2026-11-17).  The ISO keeps the files on the medium (/firmware, which /init
# mounts: userland/firmware-medium.c) and needs no more than without them.  This is checked
# first: the 640 MB of the graphical mode would otherwise win
if [ -z "$MEM" ] && [ -n "${install:-}" ]; then MEM=1G; fi   # --install: the live system and the unpacking
if [ -z "$MEM" ] && [ -n "$firmware" ]; then MEM=1G; fi
if [ -z "$MEM" ] && { [ -n "$xdm" ] || [ -n "$startx" ] || [ -n "$iso" ] || [ -n "$diskboot" ]; }; then MEM=640M; fi
if [ -n "$efi" ]; then
    # a combined image works with -bios; a split CODE image needs pflash with a VARS copy
    fw=$OVMF
    for f in /usr/share/qemu/OVMF.fd /usr/share/ovmf/OVMF.fd /usr/share/OVMF/OVMF.fd \
             /usr/share/OVMF/OVMF_CODE_4M.fd /usr/share/OVMF/OVMF_CODE.fd; do
        [ -n "$fw" ] || [ ! -f "$f" ] || fw=$f
    done
    [ -f "$fw" ] || die "no OVMF firmware found: sudo apt install ovmf  (or set OVMF=/path/to/OVMF.fd)"
    case $fw in
        *CODE*)
            vars=$(echo "$fw" | sed 's/CODE/VARS/'); tmpvars=${TMPDIR:-/tmp}/tcc-linux-ovmf-vars.$$.fd
            [ -f "$vars" ] || die "no VARS image next to $fw"
            cp "$vars" "$tmpvars"; trap 'rm -f "$tmpvars"' EXIT
            set -- -drive if=pflash,format=raw,readonly=on,file="$fw" -drive if=pflash,format=raw,file="$tmpvars" "$@";;
        *)  set -- -bios "$fw" "$@";;
    esac
    # the q35 machine (ICH9, the CD on AHCI) unless the QEMU arguments name one: on the
    # default i440fx machine the 32-bit OVMF (Debian's ovmf-ia32) fails reading the CD through
    # its IDE driver, GRUB stopped in rescue mode in 2 of 3 boots (docs/HARDWARE.md, group 6)
    machine=
    for a; do case $a in -machine|-machine=*|-M|-M=*) machine=1;; esac; done
    [ -n "$machine" ] || set -- -machine q35 "$@"
    MEM=${MEM:-384M}
fi
# screen resolution of QEMU's VGA: the preferred mode of the VGA's EDID (bochs-drm sets it,
# with or without --vga: the device is there headless too) and, for the ISO, the GRUB
# gfxpayload (see boot/mkiso.sh: read from SMBIOS OEM string 1; ",," is a literal comma in
# a QEMU option value).  The direct boot has no vga=: the tcc kernel's real-mode setup does
# not set video modes (K12 in docs/FIX-LOG.md).
RES=${RES-1024x768}
# the self-hosting image: RAM for the source tree, the build and the compilers (see
# userland/selfhost/build-kernel), the second UART captured to a file, GRUB's menu entry
# and the guest's automatic run chosen through SMBIOS OEM strings / the command line
# rootfstype=ramfs: with CONFIG_TMPFS the kernel unpacks the initramfs into a tmpfs sized at
# half of the memory it has at that moment (33 MB on a 128 MB machine), which the image
# outgrew with the window manager (2026-10-29): the unpacking stopped short of its last
# files, silently.  ramfs has no size cap (the initramfs is in RAM either way)
cmdline="console=tty0 console=ttyS0 rootfstype=ramfs${xdm:+ $xdm}${startx:+ $startx}${APPEND:+ $APPEND}"
if [ -n "$selfhost" ]; then
    MEM=${MEM:-1536M}
    mkdir -p "$O/selfhost"
    : > "$O/selfhost/ttyS1.bin"
    set -- -serial file:"$O/selfhost/ttyS1.bin" "$@"
    # the build disk (userland/selfhost/build-disk): a fresh sparse image whose first bytes
    # mark it as one, which build-kernel and build-toolchain format and build on, so that the
    # tree and the objects (1.3-1.7 GB with the GPU drivers) are not held in RAM
    if [ "${BUILD_DISK-8G}" != "" ] && [ "${BUILD_DISK-8G}" != 0 ]; then
        rm -f "$O/selfhost/build.img"
        truncate -s "${BUILD_DISK-8G}" "$O/selfhost/build.img" || die "cannot create $O/selfhost/build.img"
        printf 'TCC-BUILD-DISK' | dd of="$O/selfhost/build.img" conv=notrunc status=none
        set -- -drive if=none,id=builddisk,format=raw,file="$O/selfhost/build.img" -device ide-hd,drive=builddisk "$@"
    fi
    [ -z "$auto" ] || cmdline="$cmdline tcc.selfhost=$auto"
fi
KERNEL=${KERNEL:-$O/bzImage}
if [ -n "$diskboot" ]; then
    :                           # the test disk is the boot disk (bootindex below)
elif [ -n "$iso" ]; then
    set -- -cdrom "$O/autarkeia-$ARCH.iso" -boot d "$@"
    # one OEM string, space-separated words that grub.cfg parses: the gfxpayload, and with
    # --selfhost the menu entry to boot plus the extra kernel parameters (",," is a literal
    # comma in a QEMU option value; GRUB's "smbios --get-string 4" returns the string whose
    # index is the byte at offset 4, the string count, so a second string would hide the first)
    oem="${RES:+gfxpayload=${RES}x32,,${RES},,auto}${selfhost:+${RES:+ }menu=selfhost${auto:+ tcc.selfhost=$auto}}"
    # --install: the installer's entry, the serial console as the installer's terminal, and
    # the target disk
    if [ -n "${install:-}" ]; then
        oem="${oem:+$oem }menu=install console=ttyS0"
        mkdir -p "$O/install"
        [ -f "$O/install/disk.img" ] || truncate -s "${INSTALL_DISK-16G}" "$O/install/disk.img" || die "cannot create $O/install/disk.img"
        set -- -drive if=none,id=instdisk,format=raw,file="$O/install/disk.img" -device ide-hd,drive=instdisk "$@"
        echo "== --install: target disk $O/install/disk.img ($(du -h --apparent-size "$O/install/disk.img" | cut -f1)); the installer asks on this terminal" >&2
    fi
    [ -z "$oem" ] || set -- -smbios "type=11,value=$oem" "$@"
else
    if [ -n "$firmware" ]; then
        [ "$form" = shell ] || die "--firmware goes with the busybox image (not --nolibc or --selfhost)"
        [ -f "$O/firmware.cpio.gz" ] || die "no $O/firmware.cpio.gz: scripts/build.sh --arch $ARCH firmware"
        # QEMU's -initrd takes one file; the kernel unpacks concatenated archives one by one
        mkdir -p "$BUILD/$ARCH"
        cat "$initrd" "$O/firmware.cpio.gz" > "$BUILD/$ARCH/initramfs+firmware.cpio.gz"
        initrd=$BUILD/$ARCH/initramfs+firmware.cpio.gz
    fi
    set -- -kernel "$KERNEL" -initrd "$initrd" -append "$cmdline" "$@"
fi
# CPUs and hardware virtualization: the SMP kernel uses every virtual CPU (the self-hosting
# build runs make -j on them); KVM is 10x faster than TCG for compiling inside
# One socket per CPU: without ACPI the kernel enumerates CPUs from SeaBIOS's MP table, and
# SeaBIOS lists only the first logical CPU of each package there (QEMU's default topology
# puts every CPU in one package, which would leave the guest with one CPU).
SMP=${SMP:-$(nproc 2>/dev/null || echo 1)}; [ "$SMP" -le 8 ] || SMP=8
set -- -smp "$SMP,sockets=$SMP,cores=1,threads=1" "$@"
# -cpu host with KVM: the default qemu64 model advertises SVM, which KVM cannot pass through,
# and QEMU warns once per virtual CPU; the host's own model has no such gap
if [ "$KVM" != 0 ] && [ -w /dev/kvm ]; then set -- -accel kvm -cpu host "$@"
elif [ "$KVM" != 0 ]; then echo "   /dev/kvm is not writable: software emulation (TCG), slow for compiling" >&2; fi
# the emulated devices (--no-devices leaves them out; see the header)
if [ -n "$devices" ]; then
    # the permanent test disk (TESTDISK= leaves it out): a SATA disk on an AHCI controller of
    # its own (the machine's IDE slots go to the CD, the self-hosting build disk, the --install
    # target and devices-test's NTFS disk).  QEMU locks the image while it runs, and a second
    # QEMU on it would not start at all: when another run.sh holds it, this boot gets it with
    # snapshot=on and without locking (its contents, the writes in a throwaway overlay)
    if [ -n "${TESTDISK-$ROOT/disks/testdisk.img}" ]; then
        TESTDISK=${TESTDISK-$ROOT/disks/testdisk.img}
        [ -f "$TESTDISK" ] || { mkdir -p "$(dirname "$TESTDISK")"; truncate -s "${TESTDISK_SIZE:-10G}" "$TESTDISK" || die "cannot create $TESTDISK"; }
        snap=
        if have qemu-io && ! qemu-io -f raw -c quit "$TESTDISK" >/dev/null 2>&1; then
            snap=,snapshot=on,file.locking=off   # writes to a throwaway overlay, so no lock needed
            echo "   $TESTDISK is in use by another QEMU: attached with snapshot=on (this boot's writes to it are not kept)" >&2
        fi
        set -- -device ahci,id=testahci -drive if=none,id=testdisk,format=raw,file="$TESTDISK"$snap \
               -device ide-hd,drive=testdisk,bus=testahci.0,model="AUTARKEIA TEST",serial=AUTARKEIA-TEST${diskboot:+,bootindex=0} "$@"
    fi
    # (the stick first, so that its usb-storage device follows the xHCI controller on the command line)
    if [ -n "${USBSTICK-$O/usbstick.img}" ]; then
        USBSTICK=${USBSTICK-$O/usbstick.img}
        [ -f "$USBSTICK" ] || { mkdir -p "$(dirname "$USBSTICK")"; truncate -s 16M "$USBSTICK" || die "cannot create $USBSTICK"; }
        set -- -drive if=none,id=usbstick,format=raw,file="$USBSTICK" -device usb-storage,drive=usbstick "$@"
    fi
    vgaopts="edid=on${RES:+,xres=${RES%x*},yres=${RES#*x}}"
    set -- -vga none -device "VGA,$vgaopts" \
           -nic user,model=e1000 \
           -audiodev "${AUDIO:-none},id=snd0" -device intel-hda -device hda-duplex,audiodev=snd0 \
           -device qemu-xhci,id=xhci -device usb-tablet "$@"
else
    set -- -nic none "$@"
fi
if { [ -n "$iso" ] || [ -n "$startx" ] || [ -n "$xdm" ] || [ -n "$diskboot" ]; } && [ -z "$vga" ]; then
    # the ISO boots to the screen by default, and the graphical mode is on the screen: open
    # the window when there is a display
    if [ -n "$DISPLAY" ] || [ -n "$WAYLAND_DISPLAY" ]; then vga=1; else echo "   no display: headless (--vga to force)" >&2; fi
fi
if [ "$vga" = 1 ]; then
    set -- -serial mon:stdio "$@"               # window + serial on this terminal (Ctrl-A C: monitor)
    [ -n "$devices" ] || set -- -vga std "$@"
else
    set -- -nographic -serial mon:stdio "$@"    # explicit, so that --selfhost's -serial file: is the second port
fi
$TIMEOUT $QEMU -m "${MEM:-384M}" -no-reboot "$@"
