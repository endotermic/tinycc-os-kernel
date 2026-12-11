#!/bin/sh
# SPDX-License-Identifier: BSD-2-Clause
# tests/installer/run.sh: the guest installer's interactive mode and its refusals (installer
# stage 4, docs/INSTALLER.md; tests/installer/disk-image.sh --writer guest covers the
# automatic install and the installed system).  Boots out/<arch>/autarkeia-<arch>.iso in QEMU
# with the installer's GRUB entry (the SMBIOS OEM string menu=install) and a sparse disk:
#
#  1. interactive: the questions answered on the serial console (the disk, its name typed to
#     confirm, a login name, the root password and the user's password twice each, a host
#     name), "install: done"; then from the host: the hashes in /etc/shadow match the typed
#     passwords, the host name; the disk booted alone on SeaBIOS: a login with the password;
#  2. refusals of the automatic mode (tcc.install=auto), each with its message and the disk
#     not written (its first and last MiB unchanged): an unmarked disk, a marked disk smaller
#     than 10 GiB, a marker without user_hash, a marker with a published password's hash.
#
#  3. stage 5 (comfort): an automatic install on OVMF with a persistent NVRAM: the installer's
#     UEFI boot entry, and the disk booted through it ("Autarkeia OS" in OVMF's log); a login,
#     a file written, autarkeia-install --kernel (the old kernel kept as bzImage.prev); then the
#     ISO's upgrade (tcc.install=upgrade): /etc/shadow unchanged, the file still there, the
#     upgrade recorded, a login afterwards.
#
#  4. stage 6 (next to another system): a disk made to look like another system's (GPT, an ESP
#     named "EFI system partition" with that system's EFI/BOOT and EFI/otheros files, a 2 GiB
#     partition of its data, free space) with TCC-INSTALL-HERE on its ESP; the automatic install
#     on OVMF: the other partition, the MBR and the other files byte for byte unchanged, ours in
#     EFI/autarkeia, the marker gone, the GPT valid; the boot through our firmware entry and a
#     login; the ISO's upgrade (EFI/BOOT still the other system's) and a login afterwards.
#     (UEFI with runtime services only: on i386 the 64-bit OVMF has none, the installer refuses.)
#
#   tests/installer/run.sh [--arch x86_64|i386] [--only interactive|refusals|comfort|alongside]
#
# Logs and disks in build/<arch>/installer-test/; each QEMU run is capped (TIMEOUT, default
# 600 s for an install, 120 s for a refusal) and at 2000 MB.  Exit status: failed checks.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
. "$ROOT/scripts/lib.sh"
ONLY=
while [ $# -gt 0 ]; do
    case $1 in
        --arch) ARCH=$2; shift 2;; --arch=*) ARCH=${1#*=}; shift;;
        --only) ONLY=$2; shift 2;;
        -h|--help) sed -n '3,20p' "$0" | sed 's/^# \{0,1\}//'; exit 0;;
        *) die "unknown argument '$1' (see the header of $0)";;
    esac
done
ARCH=${ARCH:-x86_64}
case $ARCH in x86_64|i386) ;; *) die "--arch $ARCH: x86_64 or i386";; esac
need_reset; need_qemu x86_64; need_tool openssl debugfs:e2fsprogs sfdisk:fdisk; need_done
ISO=$OUT/$ARCH/autarkeia-$ARCH.iso; D=$BUILD/$ARCH/installer-test
[ -f "$ISO" ] || die "no $ISO: ./build.sh --arch $ARCH --output iso first"
mkdir -p "$D"; TMPDIR=${TMPDIR:-$BUILD/qemu-tmp}; mkdir -p "$TMPDIR"; export TMPDIR
fails=0
check() { if [ "$2" = ok ]; then echo "   ok    $1"; else echo "   FAIL  $1: $2"; fails=$((fails + 1)); fi; }
scope=; ! systemd-run --user --scope -q true 2>/dev/null || scope="systemd-run --user --scope -q -E TMPDIR=$TMPDIR -p MemoryMax=2000M --"

# start NAME DISK OEM [cdrom]: QEMU in the background, its serial console on $S, input via fd 3
start() {
    S=$D/$1.log; rm -f "$S" "$D/in.fifo"; mkfifo "$D/in.fifo"
    if [ -n "$3" ]; then set -- "$@" -drive file="$ISO",media=cdrom,readonly=on -boot d -smbios "type=11,value=$3"; fi
    disk=$2; shift 3
    # EFI=1: q35 with OVMF and the persistent NVRAM $D/vars.fd (made fresh by the caller)
    if [ -n "${EFI:-}" ]; then
        set -- -drive if=pflash,format=raw,readonly=on,file=/usr/share/OVMF/OVMF_CODE_4M.fd -drive if=pflash,format=raw,file="$D/vars.fd" "$@"
        mach=q35 cpus=1
    else mach=pc cpus=2; fi
    $scope timeout "${TIMEOUT:-600}" qemu-system-x86_64 -machine $mach,accel=kvm:tcg -m 1024 -smp $cpus \
        -display none -monitor none -serial stdio -no-reboot ${NET:--net none} \
        -drive file="$disk",format=raw "$@" < "$D/in.fifo" > "$S" 2>&1 &
    qpid=$!; exec 3>"$D/in.fifo"
}
# start_efi NAME DISK OEM: start on OVMF, again (at most 3 times) when OVMF hangs at power-on
# (no "BdsDxe" line within 45 s: it happens now and then on this host, with any serial backend
# and CPU count; the NVRAM file is not changed before that point)
start_efi() {
    for try in 1 2 3; do
        EFI=1 start "$@"
        wait_text "BdsDxe" 45 && { EFI=; return 0; }
        echo "   (OVMF hung at its start, try $try: again)"
        stop 0
    done
    EFI=
    return 1
}
wait_text() { # TEXT SECONDS
    i=0; while [ $i -lt $(($2 * 2)) ]; do grep -aqF -- "$1" "$S" 2>/dev/null && return 0; kill -0 $qpid 2>/dev/null || break; sleep 0.5; i=$((i + 1)); done
    grep -aqF -- "$1" "$S" 2>/dev/null
}
send() { sleep 0.5; printf '%s\n' "$1" >&3; }
stop() { # SECONDS to wait for QEMU to end by itself
    i=0; while kill -0 $qpid 2>/dev/null && [ $i -lt $(($1 * 2)) ]; do sleep 0.5; i=$((i + 1)); done
    kill $qpid 2>/dev/null; wait $qpid 2>/dev/null; exec 3>&-; rm -f "$D/in.fifo"
    tr -d '\r' < "$S" | sed 's/\x1b\[[0-9;?]*[a-zA-Z]//g' > "$S.txt"
}
ends() { { dd if="$1" bs=1M count=1 status=none; dd if="$1" bs=1M skip=$(( $(stat -c %s "$1") / 1048576 - 1 )) status=none; } | sha256sum | cut -c1-16; }

# ---- 1. interactive ------------------------------------------------------------------------
if [ -z "$ONLY" ] || [ "$ONLY" = interactive ]; then
    msg "installer-test $ARCH: interactive install"
    rp="root-$(head -c 6 /dev/urandom | base64 | tr -dc a-zA-Z0-9)"; up="user-$(head -c 6 /dev/urandom | base64 | tr -dc a-zA-Z0-9)"
    rm -f "$D/disk.img"; truncate -s 12G "$D/disk.img"
    start interactive "$D/disk.img" "menu=install console=ttyS0"
    ok=1
    wait_text "Install onto which disk" 120 && send sda || ok=
    [ -z "$ok" ] || { wait_text "Type the disk's name" 20 && send sda; } || ok=
    [ -z "$ok" ] || { wait_text "Your login name:" 20 && send tester2; } || ok=
    [ -z "$ok" ] || { wait_text "New root password:" 20 && send "$rp" && wait_text "New root password again:" 20 && send "$rp"; } || ok=
    [ -z "$ok" ] || { wait_text "Password for tester2:" 20 && send "$up" && wait_text "Password for tester2 again:" 20 && send "$up"; } || ok=
    [ -z "$ok" ] || { wait_text "Host name [autarkeia]:" 20 && send box1; } || ok=
    check "the questions were asked in order" "$([ -n "$ok" ] && echo ok || echo "stopped (log $S.txt)")"
    [ -z "$ok" ] || wait_text "install: done" 600
    sleep 2; stop 0
    check "interactive install: install: done" "$(grep -aq '^install: done' "$S.txt" && echo ok || echo "no (log $S.txt)")"
    check "no password echoed on the console" "$(grep -aqF -e "$rp" -e "$up" "$S.txt" && echo "a password is in the log" || echo ok)"
    if grep -aq '^install: done' "$S.txt"; then
        off=$(( $(sfdisk -d "$D/disk.img" | awk -F'[=,]' '/name="autarkeia"/ { gsub(/ /, "", $2); print $2 }') * 512 ))
        I="$D/disk.img?offset=$off"
        debugfs -R "cat /etc/shadow" "$I" 2>/dev/null > "$D/shadow"
        for who in root:$rp tester2:$up; do
            n=${who%%:*} pw=${who#*:}
            h=$(sed -n "s/^$n:\([^:]*\):.*/\1/p" "$D/shadow"); salt=$(echo "$h" | cut -d'$' -f3)
            check "shadow: $n's hash is of the typed password" "$([ -n "$h" ] && [ "$(printf '%s' "$pw" | openssl passwd -6 -salt "$salt" -stdin)" = "$h" ] && echo ok || echo "no")"
        done
        rm -f "$D/shadow"
        check "host name box1" "$([ "$(debugfs -R 'cat /etc/hostname' "$I" 2>/dev/null)" = box1 ] && echo ok || echo no)"
        msg "installer-test $ARCH: the installed disk alone on SeaBIOS: a login"
        # GRUB's default entry (the graphical login: the screen is the primary console): the
        # serial port has its own login; with the network, autarkeia-sync as root
        # 25 minutes for the session: autarkeia-sync's fetch and 222 git am runs take a while
        # (on i386 more than the 10 minutes of the other runs)
        NET="-nic user,model=e1000" TIMEOUT=1500 start installed "$D/disk.img" ""
        npatch=$(sed -e 's/#.*//' -e '/^[[:space:]]*$/d' "$ROOT/patches/tinycc/series" | wc -l)
        if wait_text "login:" 120; then
            send tester2; wait_text "Password:" 10; send "$up"; send 'echo IN-$(id -un)-$(hostname)'
            wait_text "IN-tester2-box1" 20
            send su; wait_text "Password:" 10; send "$rp"; send 'echo ROOT-$(id -un)'; wait_text "ROOT-root" 10
            send 'autarkeia-sync --no-pull tinycc; echo SYNC-DONE-$?'; wait_text "SYNC-DONE-" 1200
        fi
        send poweroff; wait_text "remounted read-only" 30; stop 15; TIMEOUT=
        check "installed disk: a login on the serial port as tester2" "$(grep -aq 'IN-tester2-box1' "$S.txt" && echo ok || echo "no (log $S.txt)")"
        check "installed disk: su with the root password" "$(grep -aq 'ROOT-root' "$S.txt" && echo ok || echo no)"
        # the kernel's line, not the banner's "remounted read-only"
        check "installed disk: poweroff found after su, the root remounted read-only" "$(grep -aqE 'EXT4-fs \([a-z0-9]+\): re-mounted [0-9a-f-]+ ro\.' "$S.txt" && ! grep -aq 'poweroff: not found' "$S.txt" && echo ok || echo no)"
        check "autarkeia-sync: src/tinycc with the $npatch patches" "$(grep -aq "src/tinycc on branch patched, $npatch patches" "$S.txt" && grep -aq 'SYNC-DONE-0' "$S.txt" && echo ok || echo "no (log $S.txt)")"
    fi
fi

# ---- 2. refusals ---------------------------------------------------------------------------
refusal() { # NAME SIZE MARKER-FILE|"" EXPECTED-TEXT
    rm -f "$D/r.img"; truncate -s "$2" "$D/r.img"
    [ -z "$3" ] || dd if="$3" of="$D/r.img" conv=notrunc status=none
    before=$(ends "$D/r.img")
    TIMEOUT=${RTIMEOUT:-120} start "refuse-$1" "$D/r.img" "menu=install tcc.install=auto console=ttyS0"
    wait_text "install: finished with status" 120; stop 5
    check "refused: $1" "$(grep -aqF -- "$4" "$S.txt" && grep -aq 'install: finished with status 1' "$S.txt" && echo ok || echo "no '$4' (log $S.txt)")"
    check "refused: $1: the disk not written" "$([ "$(ends "$D/r.img")" = "$before" ] && echo ok || echo "it changed")"
    rm -f "$D/r.img"
}
if [ -z "$ONLY" ] || [ "$ONLY" = refusals ]; then
    msg "installer-test $ARCH: refusals of the automatic mode"
    good=$(printf 'good-pass-1' | openssl passwd -6 -stdin)
    printf 'TCC-INSTALL-DISK\nroot_hash=%s\nuser=tester\nuser_hash=%s\n' "$good" "$good" > "$D/m-good"
    printf 'TCC-INSTALL-DISK\nroot_hash=%s\nuser=tester\n' "$good" > "$D/m-nouser"
    printf 'TCC-INSTALL-DISK\nroot_hash=%s\nuser=tester\nuser_hash=%s\n' "$good" "$(printf lovelace | openssl passwd -6 -stdin)" > "$D/m-published"
    refusal "an unmarked disk"            12G ""                "no disk marked TCC-INSTALL-DISK"
    refusal "a marked disk under 10 GiB"  3G  "$D/m-good"       "no disk marked TCC-INSTALL-DISK"
    refusal "a marker without user_hash"  12G "$D/m-nouser"     "lacks root_hash, user or user_hash"
    refusal "a published password's hash" 12G "$D/m-published" "one of the live image's published ones"
    rm -f "$D"/m-*
fi
# ---- 3. stage 5: the UEFI boot entry, --kernel, --upgrade -------------------------------------
if [ -z "$ONLY" ] || [ "$ONLY" = comfort ]; then
    msg "installer-test $ARCH: install on OVMF (persistent NVRAM): the UEFI boot entry"
    cp /usr/share/OVMF/OVMF_VARS_4M.fd "$D/vars.fd"
    up="user-$(head -c 6 /dev/urandom | base64 | tr -dc a-zA-Z0-9)"; rp="root-$(head -c 6 /dev/urandom | base64 | tr -dc a-zA-Z0-9)"
    rm -f "$D/disk.img"; truncate -s 12G "$D/disk.img"
    printf 'TCC-INSTALL-DISK\nroot_hash=%s\nuser=tester\nuser_hash=%s\ndefault=3\nswap=0\n' \
        "$(printf '%s' "$rp" | openssl passwd -6 -stdin)" "$(printf '%s' "$up" | openssl passwd -6 -stdin)" > "$D/marker"
    dd if="$D/marker" of="$D/disk.img" conv=notrunc status=none; rm -f "$D/marker"
    start_efi install-efi "$D/disk.img" "menu=install tcc.install=auto console=ttyS0"
    wait_text "install: finished with status" 600; stop 10
    check "OVMF install: install: done" "$(grep -aq '^install: done' "$S.txt" && echo ok || echo "no (log $S.txt)")"
    # an i386 kernel on the 64-bit OVMF (the host has no 32-bit one) gets no EFI runtime
    # services: no NVRAM; the installer says so and the disk boots by the removable path
    noruntime=; ! grep -aq 'No EFI runtime due to 32/64-bit mismatch' "$S.txt" || noruntime=1
    if [ -n "$noruntime" ]; then
        check "OVMF install: no EFI runtime (32-bit kernel, 64-bit firmware): no entry, said so" "$(grep -aq 'no firmware boot entry; the disk boots by the removable path' "$S.txt" && echo ok || echo "no (log $S.txt)")"
    else
        check "OVMF install: a firmware boot entry, first in BootOrder" "$(grep -aq 'firmware boot entry Boot[0-9A-F]* "Autarkeia OS".*first in BootOrder' "$S.txt" && echo ok || echo "no (log $S.txt)")"
    fi
    off=$(( $(sfdisk -d "$D/disk.img" | awk -F'[=,]' '/name="autarkeia"/ { gsub(/ /, "", $2); print $2 }') * 512 )); I="$D/disk.img?offset=$off"
    shadow1=$(debugfs -R "cat /etc/shadow" "$I" 2>/dev/null | sha256sum)

    msg "installer-test $ARCH: the disk alone on that NVRAM; a login, a file, autarkeia-install --kernel"
    start_efi boot-efi "$D/disk.img" ""
    if wait_text "login:" 120; then
        send tester; wait_text "Password:" 10; send "$up"; send 'echo kept-$$ > ~/keep; echo IN-$(id -un)'; wait_text "IN-tester" 20
        send su; wait_text "Password:" 10; send "$rp"
        send 'cp /boot/efi/boot/bzImage /tmp/new-bzImage && autarkeia-install --kernel /tmp/new-bzImage; echo KERNEL-$?; ls /boot/efi/boot'; wait_text "KERNEL-" 60
    fi
    send poweroff; wait_text "remounted read-only" 30; stop 15
    if [ -n "$noruntime" ]; then
        check "booted by the removable path (EFI/BOOT)" "$(grep -aq 'BdsDxe: starting Boot[0-9A-F]* "UEFI QEMU HARDDISK' "$S.txt" && grep -aq 'IN-tester' "$S.txt" && echo ok || echo "no (log $S.txt)")"
    else
        check "booted through the firmware entry" "$(grep -aq 'BdsDxe: starting Boot[0-9A-F]* "Autarkeia OS"' "$S.txt" && echo ok || echo "no (log $S.txt)")"
    fi
    check "--kernel: the new kernel in place, the old kept" "$(grep -aq 'KERNEL-0' "$S.txt" && grep -aq 'bzImage.prev' "$S.txt" && echo ok || echo "no (log $S.txt)")"

    msg "installer-test $ARCH: the ISO's upgrade (tcc.install=upgrade) of that disk, on SeaBIOS"
    EFI=
    start upgrade "$D/disk.img" "menu=install tcc.install=upgrade console=ttyS0"
    wait_text "install: finished with status" 600; stop 10
    check "upgrade: done" "$(grep -aq '^install: done: upgraded' "$S.txt" && echo ok || echo "no (log $S.txt)")"
    check "upgrade: /etc/shadow unchanged" "$([ "$(debugfs -R "cat /etc/shadow" "$I" 2>/dev/null | sha256sum)" = "$shadow1" ] && echo ok || echo "it changed")"
    check "upgrade: the user's file kept" "$(debugfs -R 'cat /home/tester/keep' "$I" 2>/dev/null | grep -q '^kept-' && echo ok || echo "gone")"
    check "upgrade: recorded in /etc/autarkeia-installed" "$(debugfs -R 'cat /etc/autarkeia-installed' "$I" 2>/dev/null | grep -q '^upgraded=' && echo ok || echo no)"
    check "upgrade: no demo account came back" "$(debugfs -R 'stat /home/ada' "$I" 2>&1 | grep -q 'not found' && ! debugfs -R 'cat /etc/passwd' "$I" 2>/dev/null | grep -q '^ada:' && echo ok || echo "ada is there")"
    start after-upgrade "$D/disk.img" ""
    if wait_text "login:" 120; then send tester; wait_text "Password:" 10; send "$up"; send 'echo IN-$(id -un)-$(cat ~/keep)'; wait_text "IN-tester-kept-" 20; fi
    send poweroff; wait_text "remounted read-only" 30; stop 15
    check "after the upgrade: login, the file there" "$(grep -aq 'IN-tester-kept-' "$S.txt" && echo ok || echo "no (log $S.txt)")"
fi
# ---- 4. stage 6: next to another system -------------------------------------------------------
if [ -z "$ONLY" ] || [ "$ONLY" = alongside ]; then
    need_reset; need_tool mkfs.vfat:dosfstools mcopy:mtools mmd:mtools mkfs.ext4:e2fsprogs; need_done
    msg "installer-test $ARCH: a disk with another system; the install next to it on OVMF"
    up="user-$(head -c 6 /dev/urandom | base64 | tr -dc a-zA-Z0-9)"; rp="root-$(head -c 6 /dev/urandom | base64 | tr -dc a-zA-Z0-9)"
    A=$D/other; rm -rf "$A"; mkdir -p "$A/data/home" "$A/esp"
    rm -f "$D/disk.img"; truncate -s 16G "$D/disk.img"
    sfdisk -q "$D/disk.img" <<SF
label: gpt
start=2048, size=$((100 * 2048)), type=C12A7328-F81F-11D2-BA4B-00A0C93EC93B, name="EFI system partition"
start=$((2048 + 100 * 2048)), size=$((2048 * 2048)), type=0FC63DAF-8483-4772-8E79-3D69D8477DE4, name="other system"
SF
    esp_off=$((2048 * 512)); oth_off=$(( (2048 + 100 * 2048) * 512 )); oth_len=$((2048 * 2048 * 512))
    truncate -s $((100 * 1048576)) "$A/esp.img"; mkfs.vfat -F 32 -n OTHERESP "$A/esp.img" >/dev/null
    export MTOOLS_SKIP_CHECK=1
    mmd -i "$A/esp.img" ::/EFI ::/EFI/BOOT ::/EFI/otheros
    printf 'the other system s fallback loader\n' > "$A/esp/BOOTX64.EFI"; printf 'the other system s loader\n' > "$A/esp/loader.efi"
    mcopy -i "$A/esp.img" "$A/esp/BOOTX64.EFI" ::/EFI/BOOT/BOOTX64.EFI; mcopy -i "$A/esp.img" "$A/esp/loader.efi" ::/EFI/otheros/loader.efi
    printf 'TCC-INSTALL-HERE\nroot_hash=%s\nuser=tester\nuser_hash=%s\ndefault=3\n' \
        "$(printf '%s' "$rp" | openssl passwd -6 -stdin)" "$(printf '%s' "$up" | openssl passwd -6 -stdin)" > "$A/marker"
    mcopy -i "$A/esp.img" "$A/marker" ::/TCC-INSTALL-HERE
    dd if="$A/esp.img" of="$D/disk.img" bs=1M seek=1 conv=notrunc status=none
    echo "the other system's file $$" > "$A/data/home/precious"
    truncate -s $oth_len "$A/data.img"; mkfs.ext4 -q -L other -d "$A/data" "$A/data.img"
    dd if="$A/data.img" of="$D/disk.img" bs=1M seek=$((oth_off / 1048576)) conv=notrunc status=none
    rm -f "$A/esp.img" "$A/data.img"
    oth_sum() { dd if="$D/disk.img" bs=1M skip=$((oth_off / 1048576)) count=$((oth_len / 1048576)) status=none | sha256sum; }
    other_before=$(oth_sum); mbr_before=$(dd if="$D/disk.img" bs=440 count=1 status=none | sha256sum)
    cp /usr/share/OVMF/OVMF_VARS_4M.fd "$D/vars.fd"
    start_efi alongside-install "$D/disk.img" "menu=install tcc.install=auto console=ttyS0"
    wait_text "install: finished with status" 600; stop 10
    if grep -aq 'No EFI runtime due to 32/64-bit mismatch' "$S.txt"; then
        check "no EFI runtime (32-bit kernel, 64-bit firmware): refused, nothing written" "$(grep -aq 'needs the firmware.s boot entries' "$S.txt" && [ "$(oth_sum)" = "$other_before" ] && echo ok || echo "no (log $S.txt)")"
    else
        check "alongside: install: done next to the other system" "$(grep -aq '^install: done: .*installed next to the other system' "$S.txt" && echo ok || echo "no (log $S.txt)")"
        check "alongside: the other system's partition byte for byte the same" "$([ "$(oth_sum)" = "$other_before" ] && echo ok || echo "it changed")"
        check "alongside: the MBR boot code untouched" "$([ "$(dd if="$D/disk.img" bs=440 count=1 status=none | sha256sum)" = "$mbr_before" ] && echo ok || echo "it changed")"
        E="$D/disk.img@@$esp_off"
        check "alongside: the other system's EFI/BOOT and EFI/otheros files the same" "$(mcopy -n -i "$E" ::/EFI/BOOT/BOOTX64.EFI - 2>/dev/null | cmp -s - "$A/esp/BOOTX64.EFI" && mcopy -n -i "$E" ::/EFI/otheros/loader.efi - 2>/dev/null | cmp -s - "$A/esp/loader.efi" && echo ok || echo "changed")"
        check "alongside: ours in EFI/autarkeia (grubx64.efi, bzImage, grub/grub.cfg)" "$(mdir -b -i "$E" ::/EFI/autarkeia 2>/dev/null | grep -q grubx64.efi && mcopy -n -i "$E" ::/EFI/autarkeia/grub/grub.cfg - 2>/dev/null | grep -q '/EFI/autarkeia/bzImage' && echo ok || echo no)"
        check "alongside: TCC-INSTALL-HERE removed from the ESP" "$(mdir -b -i "$E" ::/ 2>/dev/null | grep -q TCC-INSTALL-HERE && echo "still there" || echo ok)"
        check "alongside: the GPT valid, three partitions" "$(sfdisk --verify "$D/disk.img" 2>&1 | grep -q 'No errors' && [ "$(sfdisk -l "$D/disk.img" | grep -c '^/.*disk.img[0-9]')" = 3 ] && echo ok || echo "$(sfdisk --verify "$D/disk.img" 2>&1 | tail -1)")"
        msg "installer-test $ARCH: the disk alone on that NVRAM: through our entry; a login"
        start_efi alongside-boot "$D/disk.img" ""
        if wait_text "login:" 120; then send tester; wait_text "Password:" 10; send "$up"; send 'echo IN-$(id -un)'; wait_text "IN-tester" 20; fi
        send poweroff; wait_text "remounted read-only" 30; stop 15
        check "alongside: booted through our entry (EFI/autarkeia/grubx64.efi)" "$(grep -aq 'BdsDxe: starting Boot[0-9A-F]* "Autarkeia OS" from .*EFI\\autarkeia\\grubx64.efi' "$S.txt" && grep -aq IN-tester "$S.txt" && echo ok || echo "no (log $S.txt)")"
        # on SeaBIOS: on OVMF our entry, first in BootOrder, starts the installed system rather
        # than the CD (as on a real machine, where one picks the CD in the firmware's boot menu)
        msg "installer-test $ARCH: the ISO's upgrade of the system next to the other one (SeaBIOS boots the CD)"
        start alongside-upgrade "$D/disk.img" "menu=install tcc.install=upgrade console=ttyS0"
        wait_text "install: finished with status" 600; stop 10
        check "alongside: upgrade done" "$(grep -aq '^install: done: upgraded' "$S.txt" && echo ok || echo "no (log $S.txt)")"
        check "alongside: after the upgrade EFI/BOOT still the other system's, its partition the same" "$(mcopy -n -i "$E" ::/EFI/BOOT/BOOTX64.EFI - 2>/dev/null | cmp -s - "$A/esp/BOOTX64.EFI" && [ "$(oth_sum)" = "$other_before" ] && echo ok || echo changed)"
        start_efi alongside-after "$D/disk.img" ""
        if wait_text "login:" 120; then send tester; wait_text "Password:" 10; send "$up"; send 'echo IN-$(id -un)'; wait_text "IN-tester" 20; fi
        send poweroff; wait_text "remounted read-only" 30; stop 15
        check "alongside: a login after the upgrade" "$(grep -aq IN-tester "$S.txt" && echo ok || echo "no (log $S.txt)")"
    fi
fi
[ $fails = 0 ] && msg "installer-test $ARCH: all checks passed" || msg "installer-test $ARCH: $fails checks failed"
exit $fails
