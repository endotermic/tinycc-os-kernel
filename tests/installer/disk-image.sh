#!/bin/sh
# SPDX-License-Identifier: BSD-2-Clause
# tests/installer/disk-image.sh: installer stage 2's test (docs/INSTALLER.md): install.sh --mode
# disk --image writes an installed system from out/<arch>/autarkeia-<arch>.iso into a sparse
# disk image, with test accounts (random passwords, only their hashes are passed); the image
# is checked from the host with debugfs (owners, modes and setuid bits of the system, the
# accounts in /etc/passwd, /etc/shadow, /etc/group, fstab, the self-hosting tree's git
# repository, the firmware) and booted in QEMU on SeaBIOS and on OVMF to the system's banner,
# with the root mounted from the disk.  Then stage 3's checks, on the serial console: log in as
# the test user with the test password, the root read-write, the host name, the applet links
# kept on the disk, the banner without the demo accounts, a file written, poweroff remounting the
# root read-only (the host's e2fsck -fn finds the disk clean); on OVMF the file still there, then
# QEMU killed in the middle of a 200 MB write; the next boot replays the journal, comes up, logs
# in, the file intact, and the disk is clean at the end.
#
#   tests/installer/disk-image.sh [--arch x86_64|i386] [--size SIZE] [--swap SIZE] [--writer host|guest]
#
# --writer guest (stage 4): the image is written by the guest installer instead: a blank disk
# marked TCC-INSTALL-DISK with the hashes, the ISO booted with tcc.install=auto (the installer's
# GRUB entry chosen by the SMBIOS OEM string); then the same checks.
#
# The image is build/<arch>/disk-test/disk.img (default 12G, sparse; QEMU runs it with
# snapshot=on for the first two boots, writable for the stage-3 sessions); TIMEOUT (default 90 s) caps each boot, the QEMU process is capped at 1500 MB.
# Exit status: the number of failed checks.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
. "$ROOT/scripts/lib.sh"
SIZE=12G SWAP=512M WRITER=host
while [ $# -gt 0 ]; do
    case $1 in
        --arch) ARCH=$2; shift 2;; --arch=*) ARCH=${1#*=}; shift;;
        --size) SIZE=$2; shift 2;; --swap) SWAP=$2; shift 2;;
        --writer) WRITER=$2; shift 2;; --writer=*) WRITER=${1#*=}; shift;;
        -h|--help) sed -n '3,17p' "$0" | sed 's/^# \{0,1\}//'; exit 0;;
        *) die "unknown argument '$1' (see the header of $0)";;
    esac
done
ARCH=${ARCH:-x86_64}
case $ARCH in x86_64|i386) ;; *) die "--arch $ARCH: x86_64 or i386";; esac
need_reset; need_qemu x86_64; need_tool openssl debugfs:e2fsprogs sfdisk:fdisk; need_done
ISO=$OUT/$ARCH/autarkeia-$ARCH.iso; D=$BUILD/$ARCH/disk-test
[ -f "$ISO" ] || die "no $ISO: ./build.sh --arch $ARCH --output iso first"
mkdir -p "$D"; TMPDIR=${TMPDIR:-$BUILD/qemu-tmp}; mkdir -p "$TMPDIR"; export TMPDIR
fails=0
check() { if [ "$2" = ok ]; then echo "   ok    $1"; else echo "   FAIL  $1: $2"; fails=$((fails + 1)); fi; }

# test accounts: random passwords, only the hashes leave this script
rp=$(head -c 12 /dev/urandom | base64); up=$(head -c 12 /dev/urandom | base64)
umask 077
{ echo "user=tester"
  echo "root_hash=$(printf '%s' "$rp" | openssl passwd -6 -stdin)"
  echo "user_hash=$(printf '%s' "$up" | openssl passwd -6 -stdin)"; } > "$D/accounts"
umask 022
case $WRITER in host|guest) ;; *) die "--writer $WRITER: host or guest";; esac
if [ $WRITER = host ]; then
    msg "disk-test: $ARCH, install.sh --mode disk --image $D/disk.img --size $SIZE --swap $SWAP"
    "$ROOT/install.sh" --iso "$ISO" --mode disk --image "$D/disk.img" --size "$SIZE" --swap "$SWAP" \
        --accounts "$D/accounts" --default 3 --yes 2>&1 | sed 's/^/ /' || true
    [ -f "$D/disk.img" ] || die "install.sh wrote no image"
else
    # the guest installer: a blank disk whose first sector is the marker with the test
    # accounts' hashes and the options; the ISO booted with the installer's entry in its
    # automatic mode (SMBIOS OEM string, as run.sh does for menu=selfhost); it powers off
    msg "disk-test: $ARCH, the guest installer: the ISO booted with tcc.install=auto, a marked blank $SIZE disk"
    rm -f "$D/disk.img"; truncate -s "$SIZE" "$D/disk.img"
    { printf 'TCC-INSTALL-DISK\n'; sed 's/$//' "$D/accounts"; printf 'swap=%s\ndefault=3\nhostname=autarkeia\n' "$(( $(numfmt --from=iec "$SWAP") / 1048576 ))"; } > "$D/marker"
    [ "$(stat -c %s "$D/marker")" -le 510 ] || die "the marker is longer than a sector"
    dd if="$D/marker" of="$D/disk.img" conv=notrunc status=none
    LOG=$D/install-guest.log; rm -f "$LOG"
    scope=; ! systemd-run --user --scope -q true 2>/dev/null || scope="systemd-run --user --scope -q -E TMPDIR=$TMPDIR -p MemoryMax=2000M --"
    $scope timeout "${INSTALL_TIMEOUT:-600}" qemu-system-x86_64 -machine pc,accel=kvm:tcg -m 1024 -smp 2 \
        -display none -monitor none -serial file:"$LOG" -no-reboot -net none \
        -drive file="$ISO",media=cdrom,readonly=on -drive file="$D/disk.img",format=raw -boot d \
        -smbios type=11,value="menu=install tcc.install=auto console=ttyS0" >/dev/null 2>&1
    tr -d '\r' < "$LOG" | sed 's/\x1b\[[0-9;?]*[a-zA-Z]//g' | grep -a '^install: \|^\*\*\* install:' | sed 's/^/   /'
    check "guest installer: install: done" "$(grep -aq '^install: done' "$LOG" && echo ok || echo "no (log $LOG)")"
fi

msg "disk-test: the root file system"
off=$(( $(sfdisk -d "$D/disk.img" | awk -F'[=,]' '/name="autarkeia"/ { gsub(/ /, "", $2); print $2 }') * 512 ))
I="$D/disk.img?offset=$off"
st() { debugfs -R "stat $1" "$I" 2>/dev/null | grep -oE "Mode: +[0-7]+|User: +[0-9]+|Group: +[0-9]+" | awk '{ printf "%s%s", s, $2; s = " " }'; }
cat_() { debugfs -R "cat $1" "$I" 2>/dev/null; }
expect() { [ "$(st "$1")" = "$2" ] && echo ok || echo "mode/uid/gid $(st "$1"), expected $2"; }
check "/ is root's"                       "$(expect / '0755 0 0')"
check "/etc/shadow 0600 root"             "$(expect /etc/shadow '0600 0 0')"
check "/home/tester the user's"           "$(expect /home/tester '0755 1000 1000')"
check "/usr/bin/Xfbdev setuid root"       "$(expect /usr/bin/Xfbdev '04755 0 0')"
check "/bin/busybox setuid root"          "$(expect /bin/busybox '04755 0 0')"
check "/usr/bin/tcc root's"               "$(expect /usr/bin/tcc '0755 0 0')"
sh_=$(cat_ /etc/shadow)
check "shadow: root's new hash"           "$(echo "$sh_" | grep -q "^root:$(sed -n 's/^root_hash=//p' "$D/accounts" | sed 's/[$.]/\\&/g'):" && echo ok || echo "not there")"
check "shadow: no demo accounts"          "$(echo "$sh_" | grep -qE '^(ada|grace|dennis):' && echo "a demo account is there" || echo ok)"
check "passwd: tester, uid 1000"          "$(cat_ /etc/passwd | grep -q '^tester:x:1000:1000:' && echo ok || echo "no tester line")"
check "passwd: no empty root password"    "$(cat_ /etc/passwd | grep -q '^root::' && echo "root has none" || echo ok)"
check "no /home/ada"                      "$(debugfs -R 'stat /home/ada' "$I" 2>&1 | grep -q 'not found' && echo ok || echo "still there")"
check "fstab: root by PARTUUID"           "$(cat_ /etc/fstab | grep -qE '^PARTUUID=[0-9a-f-]+ +/ +ext4' && echo ok || echo "no root line")"
check "fstab: swap"                       "$(cat_ /etc/fstab | grep -qE '^PARTUUID=[0-9a-f-]+ +none +swap' && echo ok || echo "no swap line")"
check "self-hosting tree: git repository" "$(debugfs -R 'stat /usr/src/autarkeia/.git/HEAD' "$I" 2>/dev/null | grep -q 'Type: regular' && echo ok || echo "no /usr/src/autarkeia/.git")"
# the tree is the working copy the ISO was built from (boot/mkiso.sh: refs/autarkeia/working
# when it had changes not committed): the marker names that commit, and every file it changed
# against HEAD (up to 20) has its content in the installed tree
xorriso -osirrox on -indev "$ISO" -extract /install/repo.bundle "$D/repo.bundle" >/dev/null 2>&1
w=$(git bundle list-heads "$D/repo.bundle" refs/autarkeia/working 2>/dev/null | cut -d' ' -f1)
check "installed marker: the working copy" "$([ "$(cat_ /etc/autarkeia-installed | sed -n 's/^working=//p')" = "$w" ] && echo ok || echo "working=$(cat_ /etc/autarkeia-installed | sed -n 's/^working=//p'), the ISO's ${w:-none}")"
if [ -n "$w" ]; then
    rm -rf "$D/repo"; git init -q --bare "$D/repo"
    git -C "$D/repo" fetch -q "$D/repo.bundle" HEAD:refs/h refs/autarkeia/working:refs/w
    bad=; n=0
    for f in $(git -C "$D/repo" diff --name-only --diff-filter=AM refs/h refs/w | head -20); do
        n=$((n + 1))
        [ "$(cat_ "/usr/src/autarkeia/$f" | sha1sum)" = "$(git -C "$D/repo" show "refs/w:$f" | sha1sum)" ] || bad="$bad $f"
    done
    check "self-hosting tree: the working copy's $n changed files" "$([ -z "$bad" ] && echo ok || echo "differ:$bad")"
fi
check "git and tig installed"             "$(debugfs -R 'stat /usr/bin/git' "$I" 2>/dev/null | grep -q 'Type: regular' && debugfs -R 'stat /usr/bin/tig' "$I" 2>/dev/null | grep -q 'Type: regular' && echo ok || echo missing)"
check "mkfs.ext4 and e2fsck installed"    "$(debugfs -R 'stat /usr/sbin/mke2fs' "$I" 2>/dev/null | grep -q 'Type: regular' && echo ok || echo missing)"
fw=$(debugfs -R 'ls -p /lib/firmware' "$I" 2>/dev/null | grep -c .)
check "firmware in /lib/firmware"         "$([ "$fw" -gt 10 ] && echo ok || echo "$fw entries")"

for fw in bios efi; do
    msg "disk-test: booting on $( [ $fw = efi ] && echo OVMF || echo SeaBIOS )"
    LOG=$D/serial-$fw.log; rm -f "$LOG"
    set -- -m 512 -display none -monitor none -serial file:"$LOG" -no-reboot -net none \
        -drive file="$D/disk.img",format=raw,snapshot=on
    if [ $fw = efi ]; then
        code=/usr/share/OVMF/OVMF_CODE_4M.fd; [ -f "$code" ] || { check "OVMF boot" "no $code"; continue; }
        cp /usr/share/OVMF/OVMF_VARS_4M.fd "$D/vars.fd"
        set -- -machine q35,accel=kvm:tcg -drive if=pflash,format=raw,readonly=on,file="$code" \
            -drive if=pflash,format=raw,file="$D/vars.fd" "$@"
    else
        set -- -machine pc,accel=kvm:tcg "$@"
    fi
    scope=; ! systemd-run --user --scope -q true 2>/dev/null || scope="systemd-run --user --scope -q -E TMPDIR=$TMPDIR -p MemoryMax=1500M --"
    # OVMF hangs at power-on now and then (no BdsDxe line at all): up to three tries, as
    # tests/installer/run.sh's start_efi does
    for try in 1 2 3; do
        rm -f "$LOG"; [ $fw != efi ] || cp /usr/share/OVMF/OVMF_VARS_4M.fd "$D/vars.fd"
        $scope timeout "${TIMEOUT:-90}" qemu-system-x86_64 "$@" >/dev/null 2>&1
        [ $fw = efi ] && ! grep -aq BdsDxe "$LOG" 2>/dev/null || break
        echo "   (OVMF hung at its start, try $try: again)"
    done
    tr -d '\r' < "$LOG" | sed 's/\x1b\[[0-9;?]*[a-zA-Z]//g' | head -c 300000 > "$LOG.txt"
    check "$fw: root mounted from the disk"  "$(grep -aqE 'VFS: Mounted root \(ext4 filesystem\) readonly' "$LOG.txt" && echo ok || echo "no (log $LOG.txt)")"
    check "$fw: banner"                     "$(grep -aq '^\*\*\* Autarkeia OS:' "$LOG.txt" && echo ok || echo "no (log $LOG.txt)")"
done
# ---- stage 3: the installed system boots on to a login, writes, shuts down cleanly ------
# sessions on the serial console through a FIFO: wait for a text in the log, then type
qemu_args() { # FW: the machine for the firmware, the disk writable (no snapshot)
    set -- -m 512 -display none -monitor none -serial stdio -no-reboot -net none \
        -drive file="$D/disk.img",format=raw
    if [ "$1" = efi ]; then
        cp /usr/share/OVMF/OVMF_VARS_4M.fd "$D/vars.fd"
        echo -machine q35,accel=kvm:tcg -drive if=pflash,format=raw,readonly=on,file=/usr/share/OVMF/OVMF_CODE_4M.fd \
            -drive if=pflash,format=raw,file="$D/vars.fd" "$@"
    else echo -machine pc,accel=kvm:tcg "$@"; fi
}
start() { # NAME FW
    S=$D/$1.log; rm -f "$S" "$D/in.fifo"; mkfifo "$D/in.fifo"
    $scope timeout "${TIMEOUT:-90}" qemu-system-x86_64 $(qemu_args "$2") < "$D/in.fifo" > "$S" 2>&1 &
    qpid=$!; exec 3>"$D/in.fifo"
}
wait_text() { # TEXT SECONDS: 0 when the log has it in time
    i=0; while [ $i -lt $(($2 * 2)) ]; do grep -aqF -- "$1" "$S" 2>/dev/null && return 0; kill -0 $qpid 2>/dev/null || break; sleep 0.5; i=$((i + 1)); done
    grep -aqF -- "$1" "$S" 2>/dev/null
}
send() { printf '%s\n' "$1" >&3; }
login_() { # log in as tester; 0 when a shell answered
    wait_text "login:" 60 || return 1
    sleep 1; send tester; wait_text "Password:" 10 || return 1; send "$up"
    send 'echo LOGGED-IN-$(id -un)'; wait_text "LOGGED-IN-tester" 20
}
stop() { # wait up to SECONDS for QEMU to end by itself, else kill it
    i=0; while kill -0 $qpid 2>/dev/null && [ $i -lt $(($1 * 2)) ]; do sleep 0.5; i=$((i + 1)); done
    kill $qpid 2>/dev/null; wait $qpid 2>/dev/null; exec 3>&-; rm -f "$D/in.fifo"
    tr -d '\r' < "$S" | sed 's/\x1b\[[0-9;?]*[a-zA-Z]//g' > "$S.txt"
}
scope=; ! systemd-run --user --scope -q true 2>/dev/null || scope="systemd-run --user --scope -q -E TMPDIR=$TMPDIR -p MemoryMax=1500M --"

msg "disk-test: stage 3, SeaBIOS: log in, write, power off"
start session1 bios
if login_; then
    check "bios: login as tester with its password" ok
    send 'grep " / " /proc/mounts | sed "s/^/ROOTMOUNT /"; echo HOST-$(hostname); echo stage3-$$ > ~/f; sync; ls -l /bin/ls | sed "s/^/LSLINK /"'
    wait_text "LSLINK" 20
    check "bios: root mounted read-write"   "$(grep -aE 'ROOTMOUNT /dev/[a-z0-9]+ / ext4 rw' "$S" >/dev/null && echo ok || echo "$(grep -a ROOTMOUNT "$S" | tail -1)")"
    check "bios: host name from /etc/hostname" "$(grep -aq 'HOST-autarkeia' "$S" && echo ok || echo no)"
    check "bios: applet links on the disk" "$(grep -aq 'LSLINK l' "$S" && echo ok || echo no)"
    check "bios: the banner says installed"  "$(grep -aq '^\*\*\* installed on /dev/' "$S" && echo ok || echo no)"
    check "bios: no demo accounts in the banner" "$(grep -aq 'ada (lovelace)' "$S" && echo "listed" || echo ok)"
    send poweroff
    wait_text "remounted read-only" 30
    stop 20
    check "bios: poweroff remounts the root read-only" "$(grep -aq 'root file system remounted read-only' "$S.txt" && echo ok || echo "no (log $S.txt)")"
else
    stop 1; check "bios: login as tester with its password" "no (log $S.txt)"
fi
check "disk clean after the poweroff (host e2fsck)" "$(e2fsck -fn "$I" >/dev/null 2>&1 && echo ok || echo "e2fsck -fn reports problems")"

msg "disk-test: stage 3, OVMF: the file is still there; then a crash in the middle of a write"
start session2 efi
if login_; then
    check "efi: login" ok
    send 'echo FILE-$(cat ~/f)'; wait_text "FILE-" 20
    check "efi: the file written in the first session" "$(grep -aq 'FILE-stage3-' "$S" && echo ok || echo no)"
    send 'dd if=/dev/urandom of=$HOME/big bs=1M count=200 & sleep 2; echo WRITING'
    wait_text WRITING 30; sleep 1
    stop 0     # killed in the middle of the write: no clean shutdown
    check "efi: killed in the middle of a write" ok
else
    stop 1; check "efi: login" "no (log $S.txt)"
fi
msg "disk-test: stage 3, SeaBIOS after the crash: journal replay, the system comes up"
start session3 bios
if login_; then
    check "after the crash: the system comes up and logs in" ok
    send 'echo FILE-$(cat ~/f)'; wait_text "FILE-" 20
    check "after the crash: the earlier file intact" "$(grep -aq 'FILE-stage3-' "$S" && echo ok || echo no)"
    send poweroff; wait_text "remounted read-only" 30
    stop 20
else
    stop 1; check "after the crash: the system comes up and logs in" "no (log $S.txt)"
fi
check "disk clean at the end (host e2fsck)" "$(e2fsck -fn "$I" >/dev/null 2>&1 && echo ok || echo "e2fsck -fn reports problems")"

rm -f "$D/accounts"
[ $fails = 0 ] && msg "disk-test $ARCH: all checks passed" || msg "disk-test $ARCH: $fails checks failed"
exit $fails
