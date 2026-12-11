# Autarkeia OS

**Autarkeia OS** (Greek *autarkeia*, "self-sufficiency") is the system this repository,
`tinycc-os-kernel`, builds and releases.

Build an operating system kernel with the [Tiny C Compiler](https://repo.or.cz/tinycc.git)
instead of GCC, and boot it with a userland that tcc compiled as well.

> [!WARNING]
> **Experimental research software. Use it at your own risk.**
>
> This project is an experiment in compiling a kernel and a userland with a
> heavily patched compiler. It is not suited for any production, security-sensitive,
> safety-critical or everyday use, and it is not meant to hold or protect data you care
> about.
>
> * **Possible miscompilation.** The kernel and every program are built by a patched tcc,
>   not by the compilers their authors test with. Code that looks correct may behave
>   wrongly, crash or corrupt data, in ways no test here has found.
> * **Insecure by design.** The guest has fixed accounts with published passwords, a
>   `root` account without a password, setuid-root `busybox` and X server, and no
>   security updates. Do not expose it to a network you do not control, and do not run it
>   on a machine that holds anything of value.
> * **Destructive host scripts.** `./install.sh` overwrites the whole selected drive, and
>   the build and clean scripts delete directories. Read what a command will do and
>   double-check the target device before you confirm. Real hardware is barely tested;
>   QEMU is the supported way to run the system.
> * **No support, no stability.** Interfaces, scripts, patches and pinned versions change
>   without notice, and there is no guarantee that anything will keep working.
>
> The software is provided "as is", without warranty of any kind, and the authors accept
> no liability for any damage or loss arising from its use; see the [license](#license)
> (BSD-2-Clause for the original parts, the upstream licenses for the patches and the
> components) for the binding terms. This notice is not legal advice.

Today that is the Linux kernel on x86_64: a tinyconfig-based kernel compiled, assembled
and linked without gcc or binutils (tcc for every C and `.S` file including the 16-bit
boot code, `tools/tld` for the links) boots in QEMU into a static busybox shell (musl,
also built by tcc) with tcc itself installed in the guest, so `tcc -run hello.c` works
inside the VM. The system is self-hosting: the self-hosting image carries the pruned kernel
source, the tcc, tld and GNU make sources and the toolchain (tcc, i386-tcc, tld, make, all
static musl binaries built by tcc), and `build-kernel` inside the guest rebuilds the kernel
with them; the result boots as "generation 2" (see "Self-hosting" below). Other kernels
(OpenBSD, FreeBSD, Hurd, ...) and the arm64 target are planned but not started; the i386
target (the 32-bit x86 kernel) works since 2026-10-23, see "Targets" below.

This repository contains all of our work and only our work: the pinned source versions,
the compiler patches, the build recipes and the documentation (no kernel patch is needed since 2026-11-11). The
compiler work and the OS work live together because every change is part of one effort. The kernel, tcc, musl and busybox sources are
downloaded from their git repositories at exact commits and patched locally, so the
scripts and patches never break when upstream moves.

## Quick start

Requirements: git, GNU make, gcc (only to build tcc itself on the host; the kernel, its
host tools and the links use no gcc and no binutils), binutils' `ar` for musl and busybox,
flex, bison, bc, cpio, rsync, python3 and cpp (the X libraries: libxcb's C is generated from
xcb-proto's XML, libX11's tables are preprocessed), QEMU (`qemu-system-x86_64`); for the ISO also grub-pc-bin,
grub-efi-amd64-bin, xorriso and mtools; for `--efi` OVMF; for the self-hosting image curl or
wget (GNU make's tarball) and 1 GB of RAM for the guest (KVM access makes the guest build
ten times faster). Every script checks what it needs when it starts and names the missing
pieces with the `apt install` line, before doing anything.
About 2 GB of disk (the kernel checkout is the bulk) and 10 minutes.

```bash
./build.sh                        # asks what to build (tcc only, or the distro), target and output
./build.sh --build tcc            # only the patched tcc: out/x86_64/tcc-<version>-x86_64-linux.tar.gz
./build.sh --build distro --arch x86_64 --output iso --test     # unattended, with tcc's test suite
./build.sh --build distro --output iso --selfhost               # + the self-hosting image and its ISO entries
./build.sh --arch i386                                          # the 32-bit kernel and userland (out/i386)
./build.sh --build distro --serial                              # one step after the other (the default is parallel, below)
./run.sh --arch i386                                            # boots it in qemu-system-i386 (chosen by itself when only i386 is built)
./build.sh --clean --dry-run                                    # lists what a full clean would free (build/, out/, src/)
./build.sh --clean --arch i386                                  # removes only build/i386 and out/i386 (src/ stays)
./clean.sh                                                      # a menu of what there is to clean (build/<arch>, out/<arch>, the rest of build/, the host tcc, the tarball cache, the sources, tld's binaries), each with its size
./clean.sh --list                                               # the same as a list; ./clean.sh --dry-run build-i386 out-i386 shows what a choice frees
./run.sh                          # boots out/x86_64 in QEMU to a busybox shell; 'exit' ends QEMU
./run.sh --disk                   # the system installed on the test disk (the menu's last entry when there is one), into its graphical login
./run.sh --arch i386              # the 32-bit system; without --arch, a menu of what is built (on a terminal)
./run.sh --list                   # what out/ holds per architecture and boot form, with the missing files
./run.sh --nolibc                 # the libc-free smoke test: banner, reboot, QEMU exits
./run.sh --iso                    # the ISO (GRUB menu: the graphical login by default, then startx, then the text console) with QEMU's display window; --efi: on OVMF
./run.sh --xdm                    # direct boot into the graphical login (xdm's greeter on TinyX; the session is JWM and its desktop)
./run.sh --startx                 # direct boot into the graphical mode without a login (TinyX + JWM + links -g); --startx=URL opens that page
./run.sh --vga                    # direct boot with the display window too (--no-vga: headless)
./run.sh --selfhost               # the self-hosting image: 1.5 GB, every CPU; inside: build-kernel, send-file
scripts/selfhost-test.sh all      # the whole loop unattended: build the kernel in the guest, boot it (#2)
./install.sh                      # writes a built ISO to a USB flash drive: menus of the ISOs and the USB drives, dd with a progress bar, read-back check
./install.sh --list               # the ISOs and the USB drives it would offer (model, size, partitions and labels)
./install.sh --mode files         # FAT32 over the whole drive + the ISO's boot files + GRUB for BIOS and UEFI: the rest stays usable
./install.sh --mode disk --image vm.img --size 16G   # an installed system in a disk image (no root needed; your own accounts)
```

`./install.sh` puts an ISO on the whole drive in one of two ways (needs sudo). `--mode raw`
(the default without a terminal) copies the hybrid ISO byte for byte with `dd`; the drive then
holds only the read-only ISO. `--mode files` repartitions it (MBR, one FAT32 partition, label
`TCCOS`, `--label` for another), copies the ISO's `boot/` files onto it and installs GRUB for
BIOS (the MBR) and UEFI (`EFI/BOOT/BOOTX64.EFI`, no NVRAM entry): the same boot menu, and the
rest of the drive is ordinary storage (keep `boot/` and `EFI/`; a new kernel or initramfs is a
file copy). Needs fdisk, dosfstools, xorriso, grub-pc-bin and grub-efi-amd64-bin; Secure Boot
must be off, as for the ISO. Both ways offer only USB/removable drives, refuse any disk under a mounted system file system, ask you to
type the device name before writing and unmount the drive's partitions; `--arch ARCH` or
`--iso PATH`, `--device /dev/sdX` and `--yes` do the same unattended. With `--mode raw`, `--bs 256K` writes in
small blocks, each flushed before the next: slower, for drives that lose a block under fast
writes (the check names where the drive differs and offers to write again).

`--mode disk` installs the system instead (`docs/INSTALLER.md`): GPT,
the BIOS boot partition, an ESP, optional `--swap`, and an ext4 root with the system, the
self-hosting tree (`/usr/src/autarkeia` as a git clone, git, tig, e2fsprogs) and the firmware;
GRUB for BIOS and UEFI. It asks for your login name and a new root password (the live image's demo
accounts are not installed), or takes `--accounts FILE` with crypt hashes. With `--image FILE
--size SIZE` it writes a disk image for a virtual machine without root (fakeroot makes the file
system); on a drive (`--device`) it needs sudo and has not been tried on real hardware yet. The
installed system boots its own kernel and root on BIOS and UEFI, into its graphical login. The
live system installs itself too: the ISO's entry "Install Autarkeia OS to a hard disk", the
desktop's shortcut, or `autarkeia-install` as root.

Downloads and builds draw progress bars on a terminal (git's transfer percentages; one
step per compiled file for the builds). The totals for the kernel and busybox bars are
estimates on the first run and are corrected from the real count afterwards (`make -n`
cannot tell for those two). `./build.sh` also pins an overall bar to the bottom row of the
terminal: the whole run's percentage, the step it is in (`7/26 kernel`), the elapsed time and
an estimate of what is left. Each step weighs what it took on the last successful run
(`build/<arch>/step-times`), or a fresh-build estimate before there is one. Without a terminal,
milestone lines are printed instead and there is no overall bar; `PROGRESS=0` turns all bars
off. Full build output is in `build/<arch>/logs/`.
A build tree survives moving or renaming the repository: the steps re-run `configure` for
musl, the guest tcc and GNU make when their `config.mak`/`config.status` record another path,
and Kbuild recompiles what its dependency files point at.

Cleaning up: `./build.sh --clean` (= `scripts/build.sh clean-all`; `--clean-all` is the same)
removes everything a build made or fetched: the build trees and logs (`build/`, every
architecture), the results (`out/`), the downloads (the git clones and release tarballs in
`src/`, with the host tcc built in-tree in `src/tinycc`) and the binaries a `make` in
`tools/tld` leaves there; the next `./build.sh` fetches everything again (about 4 GB). It
refuses, and removes nothing, while a tree in `src/` has uncommitted changes, a stash, or more
commits on 'patched' than its series lists, or another branch with commits of its own (a
backup branch left by a rebase: delete it): fixes are committed in `src/<name>` and exported
with `scripts/export-patches.sh`, and nothing unexported may be lost. `./build.sh --clean --arch
ARCH` (= `scripts/build.sh clean`) removes only that architecture's `build/<arch>/` and
`out/<arch>/` and keeps the sources, so the next build needs no download;
`scripts/build.sh clean-src` removes only the sources (with the same check). Each prints what
goes with its size, and `--dry-run` (`-n`, or `DRY_RUN=1`; build.sh takes the same spellings)
prints that and removes nothing. `./clean.sh` takes the pieces one by one: on a terminal a
numbered menu of what exists now (several numbers, ranges like 1-3, `a` for all), each with its
size, what it holds and what it takes to get it back, then the total and a question before
anything goes; unattended, the names `--list` shows (`build-ARCH`, `out-ARCH`, `build-extra`,
`host-tcc`, `downloads`, `sources`, `tld-binaries`, `all`) with `--dry-run` or `--yes`. It
keeps the sources while the check above fails, does nothing while a build runs, and `host-tcc`
removes only the tcc that was built in `src/tinycc`, so the sources and the patches stay.
build.sh checks its whole command line before it runs a step,
so a mistyped step or option after `clean` aborts with nothing removed.

The kernel has two consoles: the serial port (what `./run.sh` shows in the terminal) and
the screen, tty0, with a PS/2 keyboard. `./run.sh --vga` opens QEMU's display window next to
the serial terminal, and `./run.sh --iso` does so by default (`--no-vga` for headless); a
shell runs on both consoles, an unprivileged user's (`ada`, UID 1000, logged in by `/init`
with `login -f`; `su` gives root, which has no password and cannot log in itself: `/etc/securetty` names no terminal, so the gettys refuse it, and xdm does too; the kernel has `CONFIG_MULTIUSER=y`
for this, which tinyconfig leaves out). The accounts of this proof of concept are `ada`,
`grace` and `dennis` with the passwords `lovelace`, `hopper` and `ritchie` (`userland/etc/`,
hashes in `/etc/shadow`). The gettys run login through `/usr/sbin/getty-login`
(`userland/getty-login.c`: `login -p`), so a login on tty2-tty4 or on an installed system keeps
`/init`'s `PATH` with the sbin directories, and `poweroff` and `reboot` are found there and after `su`. Builds, mounts and the self-hosting commands need root; `busybox`
and the X server `Xfbdev` are setuid root (su and login keep the privilege, the other applets
drop it; kdrive needs root for the framebuffer and the virtual terminal ioctls while the
clients run as the user). The ISO's default menu entry boots into the graphical login:
X.Org's xdm (`userland/xdm/`, its greeter linked in, since the static system cannot
dlopen it) starts the TinyX server on tty5, shows its login box with a helper window that
lists the accounts, and runs the JWM window manager (`userland/jwm/`, 2026-10-29: Xft
fonts through FreeType and fontconfig with the DejaVu faces, PNG/JPEG/XPM/XBM icons, a
tray with pager, task list and clock, two desktops) with links in graphics mode under it
as the session of whoever logs in. The login screen and the desktop have a photograph as
wallpaper (2026-11-13: the elementary OS collection, Pablo Garcia Saldana's by default;
`userland/wallpaper/` scales it to cover the screen without distorting it, centred, the
overhang cut off; JWM's menu has a Wallpaper submenu with all 15, and the choice is kept in
`~/.config/wallpaper`); JWM's tray and menus and the desktop's right-click menu are
frosted glass too (window frames stay opaque); the login box and the helper text are panes of frosted glass over
it (the wallpaper blurred and tinted, its luminance capped so that the white text keeps at
least 7:1 contrast on any photograph; the input fields opaque, dark on light, aligned on one
left edge, the active one with a blue focus outline; the mouse focuses the fields, a Log in
button submits, a Power menu restarts or shuts down the machine; anti-aliased DejaVu Sans through Xft, as on the desktop). The desktop is the file manager (`xfiles -d`, started
by JWM, 2026-11-11): `~/Desktop` as icons on the wallpaper below every window (every
account's starts with `images`, a link to the wallpapers' photographs, and its own `hello.c`,
2026-11-17), folders
opening in their own window, files that other programs put there appearing within about
two seconds, and a right-click menu on the background with the terminal, the file manager,
the browser, Restart JWM and Log out. Drives show up there too (`userland/drives.c`,
2026-12-05: `autarkeia-drives`, which /init starts as root on the live and the installed
system): a USB stick, a CD or a disk partition that nothing has mounted is mounted on
`/media/<label>` within two seconds (FAT, exFAT and NTFS owned by the desktop's user, ISO 9660
read-only, ext2/3/4 as they are; the partitions of the computer's own disks read-only, so that
another system on them finds them as it left them, only removable drives for writing) and
appears on every account's desktop with the drive icon; pulled out, it is unmounted and its
icon goes; the installer pauses it while it runs; the log is `/run/autarkeia-drives.log`. The
tray carries three icons next to the clock (`userland/tray/autarkeia-tray.c`, Xlib, in
JWM's system tray): Wi-Fi (signal bars and the network's name; a click opens a terminal
with the `wifi` tool), Bluetooth (on, off, connected) and sound (the volume of the first sound
card's Master or PCM control through ALSA's control device; a click mutes, the wheel sets the
volume); a right click on any of them shows its details. JWM's menu (the tray's
Menu button, Alt-F1) opens a terminal (mlterm 3.9.5, `userland/mlterm/`, 2026-10-30:
UTF-8, Xft text in DejaVu Sans Mono, the scrollbar on the right, several ptys per window on
Control+F2-F4; also on Ctrl-Alt-T, and the terminal links runs programs in), opens the file
manager (xfiles, `userland/xfiles/`, 2026-11-03: an icon grid with per-type icons and
thumbnails of PNG, JPEG, PNM and text files, drag and drop between its windows and into
other programs, a right-click menu in xmenu, prompts in dmenu embedded in the window on
Ctrl-L, F2 and Ctrl-N, copy/cut/paste, delete, rename, properties, Latin, Cyrillic and CJK
names through DejaVu and Unifont; also on Ctrl-Alt-F; its control script, thumbnailer and
the `xdg-open` opener are C scripts run by tcc), opens the text editor (xedit 1.2.5, 2026-11-17:
X.Org's Athena editor with syntax highlighting from its Lisp modes; also on Ctrl-Alt-E; the
file manager opens text files in it and offers it first in "Open with"), starts links or
NetSurf (3.11, 2026-11-20: a second graphical browser with real CSS 2.1 layout, JavaScript
on QuickJS (ES2023, in place of NetSurf's Duktape), PNG/JPEG/GIF/BMP/SVG images and HTTPS through libcurl and LibreSSL;
the framebuffer front end in an X window, `netsurf [-w W -h H] [URL]`; its settings in
`/usr/share/netsurf/Choices`, `~/.netsurf/Choices` per user; what scripts change after the page has
loaded is drawn: the box tree is rebuilt; `docs/NETSURF-JS.md` plans the web APIs still missing, target youtube.com), restarts JWM or logs out, and the greeter returns; Reboot and Shut down at its end
(2026-11-13) let any user end the system: busybox `reboot` and `poweroff`, allowed by
`/etc/busybox.conf`, signal `/init`, which stops every process and resets (no ACPI, so no
real power-off; under QEMU's `-no-reboot` both end QEMU). The
second entry is the graphical mode without a login
(`tcc.startx`: the TinyX X server on the framebuffer with JWM and the links browser in
graphics mode; the third entry is the text console, where `startx [URL]` opens the same,
from the screen's shell, a tty2-tty4 login or the serial console); `./run.sh --startx`
does the same for the direct boot. The root filesystem is a ramfs (`rootfstype=ramfs` on
every kernel command line): the tmpfs the kernel would use is capped at half of the early
memory, which the image has outgrown. The image is a gzip-compressed cpio
(`out/<arch>/initramfs.cpio.gz`, 42 MB; it unpacks to about 100 MB of ramfs). `run.sh`
gives the guest 384 MB for the console, 640 MB for the graphical boots `--xdm`, `--startx`
and `--iso`, and 1 GB when the firmware image comes along in the initrd (`--firmware`: its
123 MB packed and 320 MB unpacked come on top, and 512 MB ran out of memory while unpacking;
the ISO keeps the firmware on the medium instead and needs no more for it); the x86_64 kernel with the GPU drivers takes 60 MB of code itself (2026-11-17).
A real machine or another VM should have that much too: at 128 MB the kernel ran out of
memory while unpacking (2026-11-03), and on 256 MB links rescaling a photograph during a window
resize ran the memory out. The screen is a KMS display at the native resolution
(`kernels/linux/drivers.config`, 2026-10-26): on QEMU's standard VGA the bochs-drm driver
sets the mode the card's EDID prefers, which `run.sh` makes `RES` (XGA, 1024x768, by
default; `RES=1280x1024 ./run.sh` for another one), on real hardware simpledrm takes over
the framebuffer the firmware set up (UEFI GOP: the panel's native mode; on BIOS, GRUB's
`gfxpayload=auto` in `boot/mkiso.sh` picks the EDID-preferred mode), and fbcon runs on
top (DRM fbdev emulation). In VirtualBox and VMware the virtual GPU's own driver sets the mode
(2026-11-26): vmwgfx for VMware's SVGA II and VirtualBox's VMSVGA (its default for Linux
guests), vboxvideo for VirtualBox's VBoxVGA; with mouse integration (vmmouse, vboxguest),
and X follows absolute pointers (QEMU's USB tablet too). There the screen also follows the
size of the VM window: X runs on a DRM dumb buffer (KMS mode) and resizes on the driver's
hotplug event; in VirtualBox `/usr/sbin/vbox-display` asks for and passes on the window's size. The tcc build leaves the real-mode video mode setting out
(`kernels/linux/tcc.config`), so `vga=` has no effect. The ISO's first menu entry makes
the screen the primary console, the second the serial port.

Device drivers (`kernels/linux/drivers.config`, all built in): PCI; TCP/IP (IPv4, IPv6)
over Ethernet (Intel e1000/e1000e, Realtek RTL8139/RTL8169, virtio-net, USB CDC/RNDIS),
Wi-Fi (cfg80211/mac80211 with Atheros ath9k, which needs no firmware file, and the
mac80211_hwsim virtual radios), Bluetooth (USB dongles, UART controllers, the vhci virtual
controller), sound (ALSA: Intel HD Audio, AC'97, USB audio, with the OSS `/dev/dsp`
emulation so that a raw write plays), USB (xHCI/EHCI/OHCI/UHCI, HID keyboards and mice,
mass storage with FAT and ext4), the PS/2 and USB mouse (`/dev/input/mice`, evdev). `/init`
brings the network up with DHCP (busybox udhcpc, its event script a C program) and the
banner lists what was found. `run.sh` attaches QEMU's counterparts by default (`--no-devices`
leaves them out): an e1000 on the user-mode network (the host is 10.0.2.2), an HD Audio card
(`AUDIO=pa` or `pipewire` plays on the host), an xHCI controller with a USB tablet and a
16 MB USB stick image (`out/<arch>/usbstick.img`), a 10 GB SATA hard disk for tests on an
AHCI controller of its own (`disks/testdisk.img`, one for both architectures, sparse and
permanent: what the guest writes is there at the next boot; `clean.sh` lists it as test-disk
and removes it only when named, never with "all"; a second `run.sh` started while one runs gets it
as a snapshot, its writes not kept; model
"AUTARKEIA TEST" in the guest; `TESTDISK_SIZE` sets the size of a new one, `TESTDISK=` attaches
none; big enough for `autarkeia-install`; once the installer has put a system on it,
`./run.sh`'s menu has "the installed system on the test disk" as its last entry, and
`./run.sh --disk` boots it directly, like a PC after the installation: its GRUB, its graphical
login), the VGA with the `RES` EDID. There is no
emulated Wi-Fi or Bluetooth hardware in QEMU; the virtual radios and controller exercise the
stacks. `scripts/devices-test.sh` boots the image and checks every device class unattended
(`devices-test` in the guest: DHCP, ICMP and HTTP to the host, IPv6, a second port on
QEMU's igb with its own DHCP lease, the Wi-Fi interface
up, a Bluetooth controller registered, a tone written to `/dev/dsp`, USB enumeration, a FAT
filesystem on the stick, mouse motion sent through QMP, the screen at `RES`, and a WPA3
association: hostapd makes an access point of one virtual radio and the `wifi` command joins
it from the other, and an I2C HID touchpad made through `/dev/uhid`: hid-multitouch must
bind it and its finger motion must reach `/dev/input/mice`; an NTFS disk the host made with mkntfs is
read and written; the machine suspends to RAM and the CMOS clock's alarm wakes it).

For real PCs and laptops (`docs/HARDWARE.md` is the roadmap, in groups): ACPI (power button,
battery, AC, thermal zones, the CPUs of firmware without MP tables), SATA (AHCI, PIIX), NVMe and
SD card readers, exFAT and ISO 9660, the CMOS clock, hwmon; the Wi-Fi cards of laptops since
about 2013 (Intel iwlwifi, Realtek rtw88/rtw89, MediaTek MT7921/MT7922/MT7925, Qualcomm
ath10k/ath11k/ath12k, Broadcom brcmfmac on PCIe) with their firmware: `scripts/build.sh firmware`
copies the files the kernel's drivers request from linux-firmware (and `regulatory.db`) into
`out/<arch>/firmware.cpio.gz`. The ISO carries them in its `/firmware` directory,
xz-compressed, not as an initrd: GRUB reads initrds through the BIOS or UEFI disk calls, and
the firmware image alone kept the screen black for 7 s before the kernel started. `/init`
mounts the boot medium (the CD, or the USB stick the ISO was written to), hands `/firmware` to
the kernel's firmware loader and probes again the devices that asked for their files before
it was there (`userland/firmware-medium.c`); i915's files and `regulatory.db` are in the
initramfs itself. `run.sh --firmware` appends the image to the initrd of the direct boot. In the guest,
`su -c 'wifi scan'` lists the networks in range and `su -c 'wifi connect NAME PASSWORD'` joins
one (WPA2 or WPA3, then DHCP); `wifi` alone shows the state, `wifi off` leaves. The GPUs:
Intel i915 and xe, AMD amdgpu (with its DC display engine) and radeon, NVIDIA nouveau
(without GSP firmware: the GPUs before Ada), with the panel's backlight and write-combined
framebuffers (MTRR, PAT); the firmware image carries their firmware too (257 MB unpacked in
all). The i386 kernel leaves out amdgpu and xe. Touchpads and touchscreens: I2C HID precision
touchpads (hid-multitouch on the Intel LPSS and AMD I2C controllers, with the Intel and AMD pin
controllers), Elan and Synaptics SMBus touchpads, Goodix touchscreens; X sees them as a mouse
(tap to click). Wired: Intel igb/igc, Broadcom tg3, Atheros alx/atl1c/atl1e, Marvell sky2,
JMicron, Aquantia, Realtek r8152 USB dongles and docks; PCIe port services and hotplug, USB4 and
Thunderbolt docks, USB-C (UCSI). Sound: the HD Audio codecs of PCs and HDMI/DisplayPort audio,
the speaker amplifiers of recent laptops (Cirrus, TI), Intel SOF (its firmware from sof-bin) and
AMD ACP digital microphones; the kernel knows UEFI's runtime services (EFI). Power: suspend to RAM
and to idle, the CPUs' idle states, machine checks, the core temperatures; the Intel and AMD IOMMUs;
NTFS; the ThinkPad, IdeaPad, ASUS, HP, Dell and Acer keys; PAE (NX) on i386. Only QEMU has run it so far: none of this has
been tried on real hardware yet.

The boot ends with:

```
*** Autarkeia OS: Linux 7.4.0-rc5+ x86_64, #1 SMP PREEMPT ...
*** every file of this kernel was compiled, assembled and linked by tinycc (tcc, tld)
*** BusyBox v1.39.0.git (static, musl -- compiled and linked by tinycc as well)
*** tcc version 0.9.28rc 79ba990+269p (x86_64 Linux) is installed, static, musl libc:  try  tcc -run hello.c
*** file manager: nnn (? lists its keys, q quits, Enter opens a file in vi)
*** web browser: links (text mode, http and https: links https://linux.org/ or http://10.0.2.2:8000/; Esc opens the menu, q quits; links -dump URL prints a page)
*** graphical mode: startx [URL] (the X server Xfbdev on the framebuffer, the JWM window manager and its desktop, links -g only for a URL; Log out in JWM's menu, on the desktop or Alt-F1, ends it; Terminal in that menu or Ctrl-Alt-T opens mlterm; File manager there or Ctrl-Alt-F opens xfiles; Text editor there or Ctrl-Alt-E opens xedit; Web browser (NetSurf) there opens NetSurf, with CSS layout and JavaScript: netsurf [URL])
*** screen: framebuffer 1024x768 (bochs-drmdrmfb), tty1-tty6; logins on tty2-tty4 (Alt-F2..F4)
*** network: eth0 10.0.2.15 (e1000), sit0, wlan0 (mac80211_hwsim), wlan1 (mac80211_hwsim); bluetooth: no controller (btusb, hci_uart, vhci)
*** sound: HDA-Intel - HDA Intel (/dev/dsp); usb: 2 devices: QEMU USB Tablet; QEMU USB HARDDRIVE; mouse: /dev/input/mice (QEMU QEMU USB Tablet; ImExPS/2 Generic Explorer Mouse)
*** devices-test checks every device (network, Wi-Fi, Bluetooth, sound, USB, mouse, screen)
*** accounts: ada (lovelace), grace (hopper), dennis (ritchie); root has no password.  This shell is ada's; su gives root: builds, mounts and the self-hosting commands need it
*** graphical login: xdm (the ISO's default; tcc.xdm on the command line, run.sh --xdm): the greeter lists the accounts, the session is JWM and its desktop (Log out in JWM's menu returns to the greeter)
```

The kernel has SMP (`run.sh` gives the guest every host CPU, up to 8, one socket each; the CPUs
come from ACPI since 2026-11-17, from SeaBIOS's MP table before), tmpfs, two UARTs
(the second is the self-hosting image's file transfer channel), a gzip-compressed image (the
guest's busybox has no xz compressor) and runs under KVM when `/dev/kvm` is writable (`KVM=0`
for TCG).

## Self-hosting

`scripts/build.sh selfhost` (or `./build.sh --selfhost`; `--arch i386` for the 32-bit system) makes
`out/<arch>/initramfs-selfhost.cpio`:
the busybox image plus everything needed to rebuild the system inside the guest, without
gcc, binutils, flex or bison:

| In the guest | What |
|------|------|
| `/usr/src/linux-7.3.0.tar.gz` (25 MB, 10 620 files with the drivers and objtool) | the kernel source pruned to what this configuration builds: every file the host build read (from the `.*.cmd` dependency lists of `build/x86_64/linux`), all Makefile/Kbuild/Kconfig files, Kbuild's scripts, the generic, uapi and x86 headers, arch/x86's boot code and tools, the `*_shipped` sources; with the kernel patches applied |
| `/usr/src/tinycc.tar.gz`, `tld.tar.gz`, `libelf.tar.gz`, `make-4.4.1.tar.gz` | tcc with the 269 patches, the linker suite, the libelf subset objtool links against, GNU make |
| `/usr/bin/tcc`, `i386-tcc` | the compiler and the i386 cross compiler `tcc -m16` execs for the real-mode code (static, musl); the i386 image ships only `tcc`, which is that compiler |
| `/usr/bin/tld` (`ld nm objcopy readelf ar strip`), `/usr/bin/make` | the linker suite and GNU make 4.4.1, static musl binaries compiled by tcc |
| `/usr/bin/tcc-kcc`, `tcc-hostcc`, `flex`, `bison` | the Kbuild wrappers (the sources of `kernels/linux/*.c`, which the host build compiles; here C scripts; objtool is built in the guest by Kbuild itself, with `tcc-hostcc` against `/usr/lib/libelf.a`); `flex`/`bison` copy the Kconfig lexer and parser generated on the host (`/usr/share/tinycc-os-kernel/kconfig/`) |
| `/usr/bin/build-kernel`, `build-toolchain`, `send-file` | the commands (`userland/selfhost/`), see `/usr/share/tinycc-os-kernel/README`. Like `/init`, `flex` and `bison`, they are C scripts: a `#!/usr/bin/tcc -run` line, and tcc compiles and runs them in memory. The image has no shell scripts |

```bash
./run.sh --selfhost          # 1.5 GB of RAM, every CPU (SMP), ttyS1 -> out/<arch>/selfhost/ttyS1.bin,
                             # an 8 GB sparse build disk (out/<arch>/selfhost/build.img; BUILD_DISK=size or 0)
# in the guest:
build-kernel                 # unpacks the tree to /build (the build disk, else a tmpfs), tinyconfig + the fragments, the same
                             # make line as the host's kernel step; result: /build/linux/arch/x86/boot/bzImage
send-file /build/linux/arch/x86/boot/bzImage      # over ttyS1 to the host
build-toolchain              # optional: tcc + i386-tcc and tld rebuilt from source into /usr/local,
                             # which build-kernel then uses (--make: GNU make as well)
exit
# on the host:
scripts/recv-file.sh                               # -> out/<arch>/selfhost/bzImage (md5-checked)
KERNEL=out/<arch>/selfhost/bzImage ./run.sh        # boots the guest-built kernel
```

The build number counts the generations: the host build is `#1`, a kernel built inside it
`#2` (`KBUILD_BUILD_VERSION`; the banner says "generation 2: this kernel was built inside an
Autarkeia OS guest (tcc@tinycc-os-guest)"), and the image works the same inside #2.
`scripts/selfhost-test.sh` runs it unattended: `host` builds the pruned tree on the host with
the image's toolchain (49 s on 8 cores, a bzImage of the reference's size), `qemu` boots
`./run.sh --selfhost --auto` (the guest runs `build-kernel` and `send-file` itself and shuts
down: 1 min 34 s for the build on 8 virtual CPUs under KVM, 223 MB of tmpfs, 21 s for the
transfer, 2 minutes in all), `boot` boots the received kernel and checks for generation 2.
Since the GPU drivers (2026-11-17) the tree and its objects take 1.8 GB (x86_64) and 1.3 GB
(i386), more than a tmpfs can hold in 1 GB of RAM: `run.sh --selfhost` attaches a fresh sparse
disk image whose first bytes mark it as a build disk, and `build-kernel`/`build-toolchain`
format it (ext2, label `tcc-build`, `/usr/bin/build-disk`) and build there; they touch no
other disk, so on a real PC a disk is used only when it carries that mark or label
(`mke2fs -L tcc-build` by hand). With it the guest build takes 12 min 7 s (x86_64) and 7 min
52 s (i386) on 4 virtual CPUs, with 1 GB of RAM.
`AUTO=all` has the guest run `build-toolchain` first and build the kernel with its own,
second-generation tcc and tld (`./run.sh --selfhost --auto=all`), and the same test run on a
guest-built kernel (`KERNEL=out/<arch>/selfhost/bzImage scripts/selfhost-test.sh all`) builds
generation 3 inside generation 2; both verified on x86_64 and i386 (2026-10-23, and again
on 2026-11-04 with the 131-patch compiler and the drivers kernel: about 4 min per generation
on x86_64, 3 min 20 s on i386, 8 virtual CPUs).
`./run.sh --selfhost --auto=test` rebuilds the toolchain and runs tcc's own test suite on it
inside the guest (`build-toolchain --test`): ALL TESTS PASSED on both architectures
(2026-10-23, after fixes 95 and 96, which only a statically linked musl tcc shows; the
shared-object tests are skipped, the image has no dynamic loader; 2026-11-04 again with the
131-patch compiler, after the run had found fixes 126 and 127: a futex hang of the tcc-built
kernel that only this run's threaded test reaches, see `docs/FIX-LOG.md`). Sizes and times are in
`docs/PORT-NOTES.md` ("Self-hosting"). On the ISO the image is the sixth and
seventh menu entries (`./run.sh --iso --selfhost` selects them).

## Layout

| Path | What |
|------|------|
| `sources.lock` | the 48 upstream components with URL, ref and exact commit or tarball hash (or a single file's; the wallpapers: one directory of a repository, `#sparse`) |
| `scripts/fetch.sh` | shallow-clones each component at its commit into `src/<name>` (branch `base`) |
| `scripts/patch.sh` | `git am` of `patches/<name>/series` onto branch `patched` (idempotent) |
| `scripts/parallel.sh` | `build.sh` by default (`--serial` turns it off): the distro build as a GNU make -j graph; every component fetched and patched as its own job, each step started once its own sources and the steps it needs are done (the kernel next to the userland, musl while linux downloads, each of the ~30 X libraries as a step of its own, `scripts/build.sh xlib-NAME`); one make jobserver of `--jobs` slots (`--parallel=N` sets another number) shared by the steps and their own makes; output prefixed `[step]` |
| `scripts/build.sh` | the build steps (host tcc + i386-tcc, tld, kernel, musl, busybox, ncurses, nnn, libressl, zlib, libpng, the X libraries, TinyX, xdm, JWM with its font and image libraries, mlterm, xfiles with xmenu, dmenu, xprop and xrdb, xedit, the wallpapers, links, curl, NetSurf, guest tcc + i386-tcc, guest make, initramfs, selfhost, ISO) and the clean-up steps (`clean`, `clean-all`, `clean-src`) |
| `scripts/pkg-config.sh` | the pkg-config the X libraries' configure scripts and NetSurf's makefiles run: reads the `.pc` files of the tcc-built tree only, never the host's |
| `userland/xdm/` | the graphical login: xdm's configuration, server list and greeter resources, the C scripts of its setup, startup and session phases, and `xdm-help.c`, the helper text window |
| `userland/tinyx/` | the Makefile and configuration headers that build TinyX's Xfbdev without autotools |
| `userland/startx.c`, `userland/etc/` | the graphical mode's launcher (a C script: the X server, then JWM and `links -g`) and the guest's `passwd`/`group` |
| `userland/jwm/`, `userland/fontconfig/` | JWM's system configuration (`/etc/system.jwmrc`) and the menu's XPM icons; `gperf.sh`, the stand-in for gperf that fontconfig's build needs |
| `userland/tray/` | `autarkeia-tray.c`, the tray's Wi-Fi, Bluetooth and sound icons (a static Xlib program docked in JWM's system tray: `iw` for Wi-Fi, sysfs and rfkill for Bluetooth, ALSA's control ioctls for the volume; `--once` prints the state) |
| `userland/wallpaper/` | `wallpaper.c`, the desktop background (a static program: a JPEG or PNG on the root window, scaled by one factor to cover the screen, centred, the overhang cut off, published in `_XROOTPMAP_ID` for xfiles' desktop; `-s` records the user's choice, `-m` prints JWM's Wallpaper menu, `--cover` shrinks the photographs at build time); the credits file of `/usr/share/backgrounds/elementary` |
| `userland/netsurf/` | `Choices`, NetSurf's system settings (`/usr/share/netsurf/Choices`: JavaScript on with a 120 s limit per script, the DuckDuckGo HTML start page, the CA bundle, the window size) |
| `userland/mlterm/` | the terminal emulator's system configuration (`/etc/mlterm/main`, `key`, `aafont`: UTF-8, TERM, the Xft engine with DejaVu Sans Mono, the scrollbar on the right, the pty keys) |
| `userland/xfiles/` | the file manager's helpers, C scripts run by tcc: `xfilesctl.c` (the menu, drops, keys, prompts, copy/move/link/delete/rename), `xfilesthumb.c` (64x64 PPM thumbnails of PNG, JPEG, PNM and text, against the staged libpng/libjpeg/zlib), `xdg-open.c` (opens a file by its kind; text in xedit, images in links -g fitted to the window); `Xresources` (`/etc/X11/Xresources`: xfiles' font, colours and icon patterns, xmenu's look), the Unifont license note |
| `scripts/selfhost-test.sh`, `scripts/recv-file.sh` | the self-hosting loop unattended (host check, guest build, boot of the result); files sent by the guest cut out of the ttyS1 capture |
| `scripts/export-patches.sh` | regenerates `patches/<name>/` from the commits of `src/<name>` |
| `./build.sh`, `run.sh` | the user-facing selector (tcc only as a tar.gz, or the distro; `--clean`, `--clean-all`) and the QEMU boot |
| `patches/tinycc/` | 269 tcc patches in `bugfixes/` (54), `compatibility/` (150), `features/` (65): since 2026-12-11 the series reworked for upstream (one fix per patch, each with its test; `docs/UPSTREAM-REWORK.md`); the kernel needs none |
| `kernels/linux/` | Kconfig fragments (`minimal.config`, `drivers.config`, the per-architecture ones, `tcc.config`; `android.config` for the opt-in `kernel-android` step with its `tcc-btf.h`), `tcc-kcc.c` (CC) and `tcc-hostcc.c` (HOSTCC) wrappers for Kbuild, `tcc-canary.h` (the seqlock canary stub, given to every kernel compile through `KCFLAGS=-include`); C programs, compiled by `build.sh` into `build/<arch>/kcc/` for the host build and run as `tcc -run` scripts in the guest |
| `tools/tld/` | the linker suite that replaces binutils for the kernel: `ld` (GNU linker scripts, `-r`, `-pie`, `-shared`), `nm`, `objcopy`, `readelf -r`, `ar`; its own test suite |
| `tests/netsurf/` | `run.sh`, which opens the self-checking pages in `pages/` (checks through `harness.js`) with the built NetSurf on the host (`-f ram`, no window) and reports each page, the known gaps (`todo:`) and the unimplemented WebIDL members it used; it measures a URL too (uncaught script errors and where they were thrown; `--probe JS` runs a script of yours in the page to report its state); `mirror.py` saves a page with its scripts for such offline runs; `server.py` is the HTTP server of the network test pages (run.sh starts it). `browse.sh` opens the built browser on the host in an X window, for trying pages by hand (its own profile in `build/<arch>/netsurf/browse/`). The plan these serve is `docs/NETSURF-JS.md` |
| `tests/android/` | `run.sh`, which boots the opt-in Android kernel (`scripts/build.sh kernel-android` -> `out/<arch>/bzImage-android`) with `probe.c`, a static C program, as its whole initramfs: binder (a transaction and its reply on binderfs), epoll/eventfd/timerfd/signalfd, memfd, cgroup2, PSI, BPF, seccomp, overlayfs, the loop/FUSE/uinput/dma-buf devices and every namespace, one line per check |
| `tools/gperf/` | `gperf.c`, the subset of GNU gperf (C++, not on the host) that NetSurf's libhubbub and libsvgtiny generate their keyword tables with: the same lookup functions over a sorted table with a binary search; compiled by the host tcc in the netsurf step |
| `tools/libelf/` | the libelf subset the kernel's objtool needs (24 functions, ELF32 and ELF64), so that Kbuild builds the real objtool with tcc on the host and in the guest; `test.sh` compares it with a gcc/elfutils objtool |
| `userland/` | the libc-free `init.c` (the smoke-test image), `busybox-init.c` (the `/init` of the busybox image, a C script run by `tcc -run`), cpio manifests, `hello.c`; `selfhost/`: `build-kernel.c`, `build-toolchain.c`, `send-file.c`, the `flex.c`/`bison.c` stand-ins (C scripts, installed under their command names) and the guest README |
| `boot/mkiso.sh` | GRUB hybrid BIOS/UEFI ISO |
| `docs/PORT-NOTES.md` | how the port works, wrapper rules, open items, how to debug |
| `docs/FIX-LOG.md` | the per-fix log (problem, fix, verification) with the fix-to-patch map |
| `src/`, `build/`, `out/` | sources, build trees and results (not committed; `./clean.sh` removes them piece by piece with a menu, `./build.sh --clean` all three, `--clean --arch ARCH` only `build/<arch>` and `out/<arch>`, see [Quick start](#quick-start)) |
| `LICENSE`, `LICENSES/`, `REUSE.toml` | BSD-2-Clause for the original parts, the upstream licenses for the patches; the path-to-license map (see [License](#license)) |

## Patches

Patches are applied in the order of `patches/<component>/series`; the four-digit prefix of
every file is its position in that order, so `ls patches/*/*/` sorts the same way. The
directories only sort them by kind:

* **tinycc/bugfixes** (33): tcc was wrong before: a miscompile (goto chains), broken
  encodings (swapgs, mov imm, movaps), truncated constants and addends, stale symbols,
  broken out-of-tree builds, `$` in `.S` macros, a tentative definition in a named
  section, forward labels in symbol differences, an `.eh_frame` CIE in every assembler file,
  a crash on gotos out of cleanup scopes to a gone local label (and the cleanup of a
  variable run by a goto out of its initializer), and two i386 code generator bugs of this
  project's own earlier patches (the regparm indirect call, the struct zero-fill), and the
  `long` bit-scan builtins treated as 64-bit on i386, the ud1 operand size, REX.W on
  segment-register moves, the 8/16-bit relocations in the x86_64 linker and against local
  labels on i386, and regparm with floating-point arguments (all found by the new tests),
  and a `##` comment in a `.S` file lexed as token pasting.
* **tinycc/compatibility** (57): accept what GCC (and GNU as) accept, with GCC's
  semantics: builtins, `__auto_type`, `typeof_unqual`, packed enums, cast to union,
  `transparent_union`, forward aliases, `_Pragma`, `#pragma GCC visibility`, global
  register variables, inline-asm constraints and modifiers, the dead-code behaviour an
  optimizing compiler has (unreferenced statics, constant switches, trivial stubs), which
  freestanding code relies on for link-time assertions, GNU as's directive, macro,
  expression and section semantics for the kernel's `.S` files, constant immediates taken
  in the operand size (`andl $(~0xFF000000)`), named sections aligned like their
  contents (the per-cpu cache-hot variables of the SMP kernel), GNU as binary
  constants parsed independently of the libc (the musl-built tcc of the guest), and the
  32-bit kernel's, musl's and busybox's assembler forms (segment-register moves and
  prefixes, 64-bit register names as clobbers, the x87 `"t"`/`"u"` constraints on i386,
  `call *%gs:16`, an `"m"` operand when no register is left, 8/16-bit relocations in
  tcc's own linker), and from the regression tests the `"X"` constraint on i386, `"i"`
  constants printed in the width of their type, `__auto_type` without qualifiers and an
  alias to a static function declared later.
* **tinycc/features** (43): new capabilities: two-pass assembly (inline and whole files),
  GNU as macros, `--start-group`, `-S` (asm-offsets text), `-m16` with GCC's `-mregparm`
  and runtime `.code16/.code32/.code64` in one x86 assembler, inline constant-size
  memcpy/memset, the `m16-check.sh` verification, instruction-table additions (0F 01
  group, xsave, fsgsbase, three-byte opcode maps, SSSE3/SSE4.1/SHA-NI/SSE2 forms, `.octa`,
  the VEX/EVEX encodings of AVX, AVX2, BMI1/2 and the AVX-512VL subset of lib/crypto),
  and for the i386 target `-fPIC`/`-fPIE` code generation (GOT-relative through `%ebx`, no
  GOT) with the `@GOTOFF`/`_GLOBAL_OFFSET_TABLE_` assembler forms, inline 64-bit shifts and
  bit scans, and the 32-bit arithmetic folds (wrapping addends, division by a constant
  without the libgcc helpers, `__builtin_mul_overflow` without a division); constant
  propagation through locals, an inliner and the dropping of effect-free statements, so
  that the kernel's dead references fold away as under gcc; `__int128` and `unsigned
  __int128` on x86_64 (two 64-bit registers, the SysV ABI, one `mul`/`imul` for a
  64x64->128 product, `__SIZEOF_INT128__`), so that the kernel's `u128` code
  (cmpxchg128, the SLUB freelist, `mul_u64_u64_shr()`, GHASH) compiles unmodified; and
  the patches that add regression tests for the fixes to tcc's own suite
  (`tests/tests2/152`-`172`, `tests/pp/24.S`, `tests/asmtest.S`), so that `make test`
  guards them (see `docs/FIX-LOG.md`, "Tests").
* **linux/workarounds** (0): empty since 2026-11-06. The last one, the seqlock canary
  `__scoped_seqlock_bug()` as the empty stub the kernel itself uses for GCC 8, KASAN and
  UBSAN (tcc cannot prove the `ss_done` state impossible: it lives in a struct across the
  loop), is now `kernels/linux/tcc-canary.h`, given to every kernel compile through
  Kbuild's `KCFLAGS=-include` instead of a change to the tree (the ones that needed
  inlining went with tcc fix 120, the two that needed `__int128` with fix 125).
* **linux**: none since 2026-11-11, the tree is vanilla. The last one, `OBJTOOL=` for an
  external objtool (upstreamable; objtool needs libelf, which the self-hosting guest had
  not), went with `tools/libelf`, the libelf subset that lets Kbuild build the real objtool
  with tcc (tcc fixes 131 to 133 came from that build). Seventeen before it went away with tcc fixes 119
  (constant propagation through locals), 120 (the inliner), 121 (i386 division by a
  constant without the libgcc helpers), 122 (the VEX/EVEX encodings of the AVX crypto
  assembly, which the `CONFIG_AS_AVX*` probes had gated), 125 (`__int128` on x86_64),
  129 (a constant local kept across a label that a later goto reaches: the
  `ia32_fxstate_possible()` rewrite of fpu/signal.c, dropped 2026-11-06) and 130 (the
  i386 code size: the real-mode setup keeps its BIOS video mode code within the 32 KB of
  the boot protocol, so the `X86_BOOT_VIDEO_MODES` option went on 2026-11-10).

Every tcc patch compiles on its own (the series was built commit by commit) and the tip
passes `make test`, on the glibc host and inside both musl guests, including the project's
own regression tests; asm encodings were byte-compared with GNU as and semantics with gcc
as the oracle. (The kernel patches, while the tree needed any, were checkpatch-clean except
for the deliberately missing `Signed-off-by`, and carried `Assisted-by: LLM` as
Documentation/process/coding-assistants.rst asks.) Series developed with AI assistance
(Claude Code); the details of every fix are in `docs/FIX-LOG.md`.

### Changing something

```bash
scripts/fetch.sh && scripts/patch.sh        # src/tinycc on branch 'patched'
cd src/tinycc && $EDITOR tccgen.c && make && make test && git commit -a
cd ../.. && scripts/export-patches.sh --category bugfixes tinycc   # rewrites patches/tinycc/
scripts/build.sh kernel                       # rebuilds with the new compiler
```

`export-patches.sh` keeps the category of existing patches by position and puts new
commits in `--category`. To move to a newer upstream commit, change `sources.lock`,
`scripts/fetch.sh`, `git -C src/tinycc rebase --onto base ...` and export again.

## Targets

| Arch | Status |
|------|--------|
| x86_64 | works: every file of the kernel is compiled or assembled by tcc (2838 invocations including Kconfig probes and the host tools from a clean tree with the drivers of 2026-10-26, 0 gcc; the whole system rebuilt and verified with the 131-patch compiler on 2026-11-04) and linked by `tools/tld`; the real-mode code by `i386-tcc -m16`; the host tools by tcc, objtool among them since 2026-11-11 (against `tools/libelf`; a stub before); SMP; the device drivers (`kernels/linux/drivers.config`: networking, Wi-Fi, Bluetooth, sound, USB, mouse, KMS video; `scripts/devices-test.sh` passes its 18 checks); self-hosting (the kernel rebuilds itself inside the guest) |
| i386 | works (2026-10-23; the whole system rebuilt and verified with the 131-patch compiler on 2026-11-04): the 32-bit kernel (`ARCH=i386`, `kernels/linux/i386.config`) compiled by the `i386-tcc` cross compiler (2788 tcc invocations from a clean tree with the drivers, 0 gcc), linked by `tools/tld`, with the decompressor and the 32-bit vDSO as position-independent code (`-fPIE`/`-fpic`, tcc fix 74); musl, busybox and tcc built for i386 by the same compiler; boots in `qemu-system-i386` to the busybox shell; the device drivers too (`scripts/devices-test.sh --arch i386`; tcc fixes 112-114 came from this build); self-hosting as well (`scripts/selfhost-test.sh --arch i386 all`: generation 2 built inside the 32-bit guest in 1 min 32 s boots). Details in `docs/PORT-NOTES.md`, "The i386 target" |
| arm64 | not available: tcc has an arm64 code generator but its assembler cannot handle the kernel's inline asm; nothing attempted |

`./build.sh --arch` accepts all three and explains what is missing for arm64. The scripts
take `ARCH` everywhere (`scripts/build.sh`, `run.sh`, `boot/mkiso.sh`: build trees in
`build/<arch>/`, results in `out/<arch>/`), so adding a target is wiring, not restructuring:
i386 cost one case in `build.sh` (the kernel's `ARCH=i386`, `i386-tcc` as the target
compiler, `i386-libtcc1.a`, tcc's `--cpu=i386`), the `kernels/linux/i386.config` fragment
and a `qemu-system-i386` line in `run.sh`; the rest was compiler and linker work. Other
kernels would get `kernels/<name>/` and `patches/<name>/`.

## Releases

The release is in the image's `/etc/os-release`, and the boot banner prints it.

* **v1.2 "Teleios"** (2026-12-11): the system installs itself on a hard disk. On top of v1.1:
  * **Installer** (`docs/INSTALLER.md`): the ISO's entry "Install Autarkeia OS to a hard disk",
    the live desktop's shortcut and `autarkeia-install` put the system on a disk (GPT, an ESP,
    an ext4 root, optional swap; GRUB for BIOS and UEFI with its UEFI boot entry) with your own
    accounts instead of the demo ones; `--upgrade` renews an installed system, `--alongside`
    installs next to another system (UEFI only), `--kernel` installs a kernel built on the
    machine. From an ISO built with `--selfhost` the installed system keeps the self-hosting
    tree as a git clone (`/usr/src/autarkeia`, with git 2.56.1 and tig 2.6.1) and
    `autarkeia-sync` pulls the sources; the release ISOs carry no self-hosting image and
    install the system alone.
    From a Linux host: `install.sh --mode disk`. Tested in QEMU on both architectures
    (`tests/installer/`), not on real hardware yet.
  * **Virtual machines:** the vmwgfx and vboxvideo display drivers, mouse integration (vmmouse,
    vboxguest, absolute pointers in X), and in VirtualBox the screen follows the window's size.
  * **Boot:** the ISO keeps the firmware on the medium instead of in a second initrd (the menu
    to the kernel in 5 s instead of 13 s in QEMU); the kernel's EFI stub is built by tcc, the
    i386 kernel makes EFI runtime calls (32-bit UEFI), KASLR is on for x86_64.
  * **Desktop:** tray icons for Wi-Fi, Bluetooth and sound; USB sticks, CDs and disk partitions
    are mounted on `/media/<label>` and appear on the desktop.
  * **Sources:** Linux 7.4-rc5 (master of 2026-11-30, still no kernel patches), tinycc mob
    79ba990, musl, busybox (1.39.0.git), nnn and linux-firmware at their branch heads;
    e2fsprogs 1.47.4, git and tig are new: 71 components.
  * **Compiler:** 269 tcc patches: fixes 146 to 190 (among them `-mcmodel=large`, `ms_abi`,
    `-mrtd`, `-S`, 16-bit addressing and jump relaxation in the assembler, AVX-512), and since
    2026-12-11 the series reworked for upstream, one fix per patch, each with its test
    (`docs/UPSTREAM-REWORK.md`).
  * **Tools:** `clean.sh` (a menu of what there is to clean), a permanent test disk and
    `--disk` in `run.sh`, the opt-in `kernel-android` step with its probe (`tests/android/`).
* **v1.1 "Teleios"** (2026-11-25): the first public release with ISOs to download, under the
  system's name **Autarkeia OS** (`/etc/os-release`, the boot banner, the GRUB menu, the xdm
  login, the logo). The ISOs are `autarkeia-<arch>.iso`; the release lists every package
  (`scripts/package-list.sh`); the website is `site/`, served by GitHub Pages from the `gh-pages` branch
  (`git push origin $(git subtree split --prefix site HEAD):refs/heads/gh-pages`). Tested in VirtualBox (BIOS
  and EFI, VBoxVGA and VMSVGA): GRUB now asks for a desktop video mode on VirtualBox and VMware,
  whose firmware reports no EDID (it was 640x480, which cut off the login screen). mlterm gets 2
  px between lines (DejaVu Sans Mono's underscore was clipped). NetSurf's
  `scrollWidth`/`scrollHeight` count the content that overflows.
* **v1.0 "Teleios"** (2026-11-24): a complete small system. On top of v0.1:
  * **Targets:** i386 next to x86_64, both self-hosting, the kernel built from vanilla Linux with no
    kernel patches (the real objtool built by tcc against `tools/libelf`).
  * **Desktop:** a graphical session (TinyX with Composite, JWM, the xdm login, the mlterm terminal,
    wallpapers, xedit).
  * **Real hardware:** drivers in seven groups (ACPI, storage and RTC; Wi-Fi with wpa_supplicant;
    GPU; touchpads; Ethernet, PCIe and USB4; sound and EFI; power, IOMMU and NTFS). It boots to the
    desktop on a real laptop (an Acer Aspire); `install.sh` writes the ISO to a USB stick.
  * **Browsers:** links with a CSS subset, and NetSurf 3.11 with JavaScript on QuickJS. NetSurf
    renders YouTube's home, search and video pages; 63 NetSurf patches; `tests/netsurf/` holds
    30 test pages.
  * **Compiler:** 162 tcc patches, recorded in `docs/FIX-LOG.md`.
* **v0.1 "Protoktistos"** (2026-10-22): the first bootable state. Linux x86_64 built entirely
  by tcc (no gcc, no binutils: tcc assembles, `tools/tld` links), booting into a tcc-built
  musl/busybox userland with tcc in the guest, self-hosting (the guest rebuilds its kernel),
  as a kernel+initramfs pair or a BIOS/UEFI ISO.

## Related work

Autarkeia OS is built with tinycc, and so on the work of everyone who wrote and maintains it.
It was not the first to build a Linux kernel or a system with tcc. The projects below came
before it. This project was started without knowing most of them and uses none of their
code; its reviewers on the tinycc-devel list (thread of 2026-11-25) pointed them out.

* **[TCCBOOT](https://bellard.org/tcc/tccboot.html)** (Fabrice Bellard, 2004): a boot loader
  that compiles a Linux 2.4 kernel from its source with tcc and boots it. The first Linux
  kernel built by tcc.
* **[Linux 4.6 built with tcc](https://github.com/susematz/linux/tree/tcc46)** (Michael Matz):
  a kernel tree that tcc compiles, with a few small kernel changes where they keep tcc simple
  (`README.tcc` there). This project takes the other side of that trade: no kernel changes,
  more compiler.
* **[linux-tcc](https://codeberg.org/aggi/linux-tcc)** (Michael Ackermann): the Linux 2.4.37
  kernel of TCCBOOT kept working with current tcc, compiled and linked by `i386-tcc` with its
  `Kbuild.sh`. This project builds and boots it as a test of the patched tcc; tcc fixes 168,
  170, 171 and 178 came from it.
* **[Tinyfront OS](http://tinyfront.mooo.com/docs.html)** (Tinycc/OS, Michael Ackermann): a
  complete static system for i586 on linux-tcc and musl, about 500 packages built by
  `i386-tcc`, with a manual on keeping a system within the reach of the tinycc toolchain.
  Its author's acceptance tests of this project's tcc patches found fixes 169 and 179 to 183.
* **[tiny-bootstrap](https://codeberg.org/aggi/tiny-bootstrap)** (Michael Ackermann):
  bootstrapping current tcc and linux-tcc from a small seed, so that the compiler binary need
  not be trusted. This project's tcc patches have not been through such a bootstrap yet.
* **[pnut](https://github.com/udem-dlteam/pnut)**: a C compiler that produces POSIX shell and
  can bootstrap tcc; tiny-bootstrap uses it.
* **[live-bootstrap](https://github.com/fosslinux/live-bootstrap)** and
  **[Fiwix](https://www.fiwix.org/)**: a bootstrap from a minimal binary seed to a full
  system, and the small Unix-like kernel that tcc compiles on its way.

## Pinned versions

| Component | Version | Commit |
|-----------|---------|--------|
| tinycc | mob, 2026-11-27 (0.9.28rc) | 79ba9908 |
| linux | master, 2026-11-30 (7.4.0-rc5); fetched from kernel.org, GitHub as fallback | 19cc08c1 |
| musl | master, 2026-10-14 (1.2.6+) | 7813e911 |
| busybox | master, 2026-11-27 (1.39.0.git) | 9c79b6b1 |
| make | 4.4.1 (release tarball, sha256 in `sources.lock`; the guest's make for self-hosting) | dd16fb1d... |
| ncurses | 6.5 (release tarball, sha256 in `sources.lock`; wide-char static library for nnn, the consoles' terminfo compiled in; 1 patch: smcup/rmcup for the Linux console, whose alternate screen the kernel implements) | 136d91bc... |
| nnn | master, 2026-11-22 (5.3+; the guest's file manager, static, musl, built by tcc against that ncurses) | a93d0bd4 |
| musl-fts | v1.2.7 (only its `fts.h`: nnn includes the header, which musl lacks) | 0bde52df |
| libressl | 4.4.0 (release tarball, sha256 in `sources.lock`; libcrypto, libssl and libtls, static, musl, built by tcc unpatched without assembly: the TLS library of links; its `cert.pem`, Mozilla's root store, is the guest's `/etc/ssl/cert.pem`) | 7d02522a... |
| links | 2.30 (release tarball, sha256 in `sources.lock`; the guest's web browser: text mode and graphics mode (its X driver on the TinyX server: `startx`), static, musl, with TLS from that LibreSSL, so http:// and https://; FreeType text in the fonts fontconfig finds; 3 patches: a subset of CSS (stylesheets, simple selectors; widths, alignment, colours, bold/italic/underline, display:none, inline list items, form control widths; no box model), CSS fonts (font-family through fontconfig, font-size), and hidden list items that hid their siblings) | 7f0d54f4... |
| tinyx | master, 2024 (Tiny Core's kdrive fork of X server 1.2: Xfbdev on the framebuffer, no XKB, no xinput; built by `userland/tinyx/Makefile` without autotools; 11 patches: xorgproto's headers instead of libXext's and libXtst's, the drawable in Damage events, the Composite extension from X server 1.2.0 with its cw wrapper (for xcompmgr), -nocursor (no X-shaped pointer before the greeter or JWM sets one), opaque alpha in colours of the ARGB visual, the server kept out of the OOM killer's choice, a shadow framebuffer in RAM, absolute evdev pointers (VM mouse integration) and their wheel (2026-12-05), fbCopyWindow under Composite, and the KMS mode that follows the display's size) | feab72ca |
| curl | 8.23.0 (release tarball; libcurl for NetSurf's fetcher and the guest's `/usr/bin/curl`: HTTP/1.1, HTTPS with TLS from that LibreSSL, FTP; static, musl, built by tcc unpatched; without eventfd, which the guest kernel lacks) | 8dadd7d2... |
| xcb-util, xcb-util-image, xcb-util-keysyms, xcb-util-wm | 0.4.1, 0.4.1, 0.4.1, 0.4.2 (release tarballs; what libnsfb's X surface needs: atoms, aux, events, images, keysyms, ICCCM; static, musl, built by tcc unpatched) | 5abe3bbb..., ccad8ee5..., 7c260a52..., 62c34e21... |
| quickjs | 2026-06-04 (release tarball; Fabrice Bellard's ES2023 JavaScript engine, MIT: NetSurf's JavaScript, compiled into it by the netsurf step from `src/quickjs`; tcc compiles it unpatched with tcc's `<stdatomic.h>`, and its own test suite passes with a tcc-built `qjs`) | b376e839... |
| netsurf | 3.11 (the "netsurf-all" release tarball: the NetSurf browser with its libraries libcss, libdom, libhubbub, libparserutils, libwapcaplet, libnsfb, libnsgif, libnsbmp, libsvgtiny, librosprite, libnsutils, libnspsl, libnslog, libutf8proc, the nsgenbind tool; its bundled Duktape JavaScript engine (ES5.1) is replaced by QuickJS; the framebuffer front end on libnsfb's X surface with FreeType text, static, musl, all built by tcc; 63 patches: the OpenSSL 1.1 API with current LibreSSL, talloc's va_copy when `__GNUC__` is 2, `-Wl,--trace` only for a linker that has it, and the lexer headers of nsgenbind and libnslog generated before their parsers are compiled, for parallel make, the bindings' Duktape C API implemented on QuickJS (`duk_quickjs.c`, NETSURF_USE_QUICKJS), libnsfb's X window closing on WM_DELETE_WINDOW (JWM's close button and Alt-F4) with the page title as its title, resizable and maximizable, with the X server's pointer, event listeners fixed (options objects, several per event, each run once, libdom's target phase), DOM changes after load drawn (the box tree rebuilt, loaded images taken over), local `.js` files loaded as scripts, DOMContentLoaded and the window's listeners, list indexes and HTMLCollection, WebIDL members that scripts can replace, the web APIs current sites expect written in JavaScript (`webapi.js`: selectors, DOM methods, element styles and geometry, event constructors, storage, URL, text encoding, docs/NETSURF-JS.md phase 1), XMLHttpRequest and fetch over the fetch layer (any request method; phase 2), MutationObserver, IntersectionObserver and ResizeObserver with libdom's mutation events fixed (removeChild once, replaceChild, nodeValue) and the CharacterData methods (phase 3), the framebuffer scheduler running timeouts in time order, the DOM a Web Components polyfill needs (traversal, interface objects, template content, the real tree under a patched one, events at the Window, MessageChannel; libdom event targets that no longer read freed memory; phase 4: YouTube's app boots; then the DOM fixes that let it build its search results: innerHTML starting with a comment, Attr, textContent, template cloning, the script_timeout option honoured, style on SVG elements; then libdom's class list following a changed class, load and error events of images, document.all, interface names: YouTube's search results show with their thumbnails; CSS custom properties and var() in libcss, boxes with opacity 0 not drawn; margins not collapsing into fixed boxes, createElementNS's names, style sheets added by scripts, CSS.supports; SVG paths plotted on the framebuffer, mask-image for icons, SVGElement, inline SVG, arc flags in libsvgtiny, an Origin header on cross-origin requests, :is() and :where(), bindings that check their object, stretched flex items, translucent colours, inline-flex lines, the body's overflow on the viewport, history URLs and script scrolling, a JavaScript heap per page, scripts run once, attribute names as the parser makes them), and NETSURF_JS_TRACE (names the unimplemented WebIDL members a page uses; `tests/netsurf/run.sh` runs the test pages); `tools/gperf` stands in for gperf) | 4dea880f... |
| zlib, libpng | 1.3.1, 1.6.59 (release tarballs; static, musl, built by tcc unpatched, libpng by hand without its configure; links' graphics mode needs libpng) | 9a93b2b7..., 86a3e4b5... |
| xorgproto, xtrans, libXau, libXdmcp, xcb-proto, libxcb, libX11 | 2025.1, 1.6.0, 1.0.12, 1.1.5, 1.17.0, 1.17.0, 1.8.14 (release tarballs; the X protocol headers and the client libraries of links' X driver, static, musl, built by tcc unpatched with `scripts/pkg-config.sh`; libXdmcp for its header only) | d6f89f65..., 936b74c6..., 2402dd93..., 31a7abc4..., 392d3c96..., 2c692874..., ebb8a585... |
| libfontenc, libXfont | 1.1.9, 1.5.4 (release tarballs; the server's font library with its built-in fonts, no FreeType; 1 patch: libXfont's stubs weak under tcc as under GCC) | 94163053..., 59be6eab... |
| libICE, libSM, libXext, libXt, libXmu, libXpm, libXaw | 1.1.2, 1.2.6, 1.3.7, 1.3.1, 1.3.1, 3.5.20, 1.0.16 (release tarballs; the toolkit of xdm's greeter and xedit, static, musl, built by tcc unpatched; libXaw 1 patch: a text property whose font is missing keeps its colours) | 1da62f73..., 166b4b50..., 6564608d..., cf221218..., 5c8f44e2..., 736704d8..., 012f90ad... |
| xdm | 1.1.17 (release tarball; the graphical login, static, no PAM; built with Xft; 6 patches: the greeter linked in instead of dlopened, the greeter's background cut from a root window pixmap (`backgroundProperty`: the frosted wallpaper), the text cursor kept inside the input field, one left edge for the input fields, a focus outline around the active field, mouse focus with a Log in button and a power menu) | b1d1db9b... |
| jwm | 2.4.6 (release tarball; the window manager, static, musl, with every optional library tcc can build: Xft, XRender, Xinerama, PNG, JPEG, XPM, XBM, Shape, Xmu; 3 patches: text drawn with Xft directly where Pango is absent, `__builtin_expect` under tcc, frosted glass for the tray and the menus) | b5871ec2... |
| libXrender, libXinerama, libXft | 0.9.13, 1.1.5, 2.3.9 (release tarballs; static, musl, built by tcc unpatched) | bf264b68..., 2efa855c..., 47c157fb... |
| expat, freetype, fontconfig | 2.9.0, 2.15.0, 2.16.0 (release tarballs; the Xft font stack, static, musl, built by tcc unpatched; fontconfig's object-name hash generated by `userland/fontconfig/gperf.sh` in place of gperf, which the host lacks; its configuration is the image's `/etc/fonts`) | 16afbb9c..., 91866274..., 6a33dc55... |
| jpeg | 9f (IJG's libjpeg, release tarball; static, musl, built by tcc unpatched: JWM's JPEG icons and wallpapers) | 04705c11... |
| dejavu-fonts | 2.37 (release tarball; DejaVu Sans, Sans Bold and Sans Mono as the image's `/usr/share/fonts/TTF`, Bitstream Vera license, with the license file) | fa9ca4d1... |
| liberation-fonts | 2.1.5 (release tarball; Liberation Sans, Serif and Mono in all four styles in `/usr/share/fonts/TTF`, staged by the links step: metric-compatible with Arial/Helvetica, Times New Roman and Courier New, which fontconfig maps to them; SIL OFL 1.1, with the license file) | 7191c669... |
| xfiles | master, 2025-04-06 (the file manager: C99, Xlib + Xft + Xpm + Xrender + Xcursor + Xext, static, musl; 1 tcc fix, 115; 5 patches: Control+A/Control+H and the `_CONTROL_GOTO` key commands, fontconfig patterns destroyed once, the desktop mode `-d`, the background colour on servers without a 32-bit visual, the desktop's icons on the root window's wallpaper) | c47a0d98 |
| libXfixes, libXcursor | 6.0.1, 1.2.3 (release tarballs; the two X libraries xfiles needs beyond the stack above, built by tcc unpatched) | e69eaa32..., 74e72da2... |
| xmenu | master, 2026-04-14 (the pop-up menu of xfiles' right click; 6 patches: a build without Imlib2, fontconfig patterns destroyed once, keys translated without XKB, Down/Up with nothing selected, the layers composed in ARGB32 on servers without a 32-bit visual, frosted glass) | bd012b1e |
| dmenu | 5.4 (release tarball; the prompt xfiles embeds: the address bar, names; 1 patch: bitmap fonts as glyph fallbacks) | 8fbace2a... |
| xedit | 1.2.5 (release tarball; the text editor: Athena widgets, syntax highlighting by its own Lisp interpreter; built by tcc unpatched) | 733460cb... |
| xprop, xrdb | 1.2.8, 1.2.2 (release tarballs; X.Org's property tool, which the control script changes the window's directory with, and the resource loader the session runs on `/etc/X11/Xresources`; built by tcc unpatched) | a8394338..., db2d774a... |
| wallpapers | LinuxKits/Distro-wallpapers `main`, 2022-09-18, the directory "Elementary OS" alone (a partial clone of a 2 GB repository: 65 MB fetched; elementary OS's wallpapers, photographs published on Unsplash under its license; the 15 JPEGs are shrunk to cover 1920x1200 by the build, 5.3 MB in the image; credits in `userland/wallpaper/README.elementary`) | 6fee171a |
| e2fsprogs | 1.47.4 (release tarball; the installer's ext4 tools mke2fs (mkfs.ext4), e2fsck (fsck.ext4) and tune2fs, static, musl, in /usr/sbin of the images; its own libuuid and libblkid; 2 patches for compilers that are not GCC (`__GNUC_PREREQ` defined, 64-bit `ext2_loff_t` on i386); its `make check`, 389 tests, passes on both arches) | da274408... |
| git | 2.56.1 (release tarball; version control in the self-hosting image and for the installed system: smart HTTPS through the tcc-built libcurl and LibreSSL, static, musl, no Rust, Perl, Python, Tcl/Tk or gettext; built by tcc unpatched, its `make all` needs tcc fix 177 (`--allow-multiple-definition`); its test suite passes, the encoding tests with a musl `iconv` command) | fd0c0495... |
| tig | 2.6.1 (release tarball; the ncurses front end of git, in the self-hosting image; built by tcc unpatched; its 150 tests pass with that git) | 5adeabdc... |
| libnl | 3.12.0 (release tarball; only libnl-3 and libnl-genl-3, static, musl, built by tcc unpatched: the netlink library of wpa_supplicant, hostapd and iw) | fc51ca71... |
| wpa_supplicant, hostapd | 2.12, 2.12 (release tarballs; the Wi-Fi client and access point, static, musl, nl80211 through libnl, WPA2/WPA3 (SAE, OWE), 802.11r and enterprise EAP with TLS from LibreSSL, built by tcc unpatched; their build configurations are `userland/wifi/*.config`) | 08e23937..., f4350256... |
| iw | 6.17 (release tarball; nl80211 from the shell, built by tcc unpatched) | 7d182e49... |
| linux-firmware | main, 2026-11-30, a partial clone with only the directories of the kernel's drivers checked out (the `#sparse` lines of `sources.lock`); `scripts/build.sh firmware` takes the files the drivers request into `out/<arch>/firmware.cpio.gz` (Wi-Fi, Bluetooth, Ethernet and GPU firmware: 1 517 files, 257 MB unpacked; not NVIDIA's GSP firmware), with the licences of linux-firmware | 3c804b10 |
| wireless-regdb | 2026.09.03 (release tarball; `regulatory.db`, the channels and powers per country, ISC licence; part of the firmware image) | b22e0901... |
| unifont | 18.0.01 (a single PCF file, sha256 in `sources.lock`; GNU Unifont as the fallback font for the scripts DejaVu lacks, OFL-1.1 / GPL-2.0-or-later with the font exception; `userland/xfiles/LICENSE.unifont`) | 3f770242... |

## License

The original parts of this repository (the scripts, `tools/tld`, `kernels/`, `userland/`,
`boot/`, the documentation, the `series` files) are under the
[BSD-2-Clause](LICENSE) license, so that they can be used by GPL and by BSD projects
alike. The patches are derivative works of the component they modify and carry its
license: `patches/tinycc/` is LGPL-2.1-or-later (a kernel patch would be GPL-2.0-only; none is needed),
`patches/ncurses/` is X11, `patches/links/` GPL-2.0 like Links (texts in `LICENSES/`, notes in `patches/<component>/LICENSE`). A future component gets the same
treatment: `patches/freebsd/` would be BSD-2-Clause, `patches/openbsd/` ISC, `patches/hurd/`
GPL-2.0-or-later.

Every source file carries an `SPDX-License-Identifier` line; `REUSE.toml` maps the rest
(following the [REUSE](https://reuse.software) specification, `reuse lint` checks it). The
built images contain GPL software (kernel, busybox); `sources.lock` plus `patches/` is
their corresponding source.
