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
#   tests/installer/run.sh [--arch x86_64|i386] [--only interactive|refusals|comfort]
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
        NET="-nic user,model=e1000" start installed "$D/disk.img" ""
        npatch=$(sed -e 's/#.*//' -e '/^[[:space:]]*$/d' "$ROOT/patches/tinycc/series" | wc -l)
        if wait_text "login:" 120; then
            send tester2; wait_text "Password:" 10; send "$up"; send 'echo IN-$(id -un)-$(hostname)'
            wait_text "IN-tester2-box1" 20
            send su; wait_text "Password:" 10; send "$rp"; send 'echo ROOT-$(id -un)'; wait_text "ROOT-root" 10
            send 'autarkeia-sync --no-pull tinycc; echo SYNC-DONE-$?'; wait_text "SYNC-DONE-" 600
        fi
        send poweroff; wait_text "remounted read-only" 30; stop 15
        check "installed disk: a login on the serial port as tester2" "$(grep -aq 'IN-tester2-box1' "$S.txt" && echo ok || echo "no (log $S.txt)")"
        check "installed disk: su with the root password" "$(grep -aq 'ROOT-root' "$S.txt" && echo ok || echo no)"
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
    check "OVMF install: a firmware boot entry, first in BootOrder" "$(grep -aq 'firmware boot entry Boot[0-9A-F]* "Autarkeia OS".*first in BootOrder' "$S.txt" && echo ok || echo "no (log $S.txt)")"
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
    check "booted through the firmware entry" "$(grep -aq 'BdsDxe: starting Boot[0-9A-F]* "Autarkeia OS"' "$S.txt" && echo ok || echo "no (log $S.txt)")"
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
[ $fails = 0 ] && msg "installer-test $ARCH: all checks passed" || msg "installer-test $ARCH: $fails checks failed"
exit $fails
