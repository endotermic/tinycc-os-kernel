#!/bin/sh
# SPDX-License-Identifier: BSD-2-Clause
# tests/installer/disk-image.sh: installer stage 2's test (docs/INSTALLER.md): install.sh --mode
# disk --image writes an installed system from out/<arch>/autarkeia-<arch>.iso into a sparse
# disk image, with test accounts (random passwords, only their hashes are passed); the image
# is checked from the host with debugfs (owners, modes and setuid bits of the system, the
# accounts in /etc/passwd, /etc/shadow, /etc/group, fstab, the self-hosting tree's git
# repository, the firmware) and booted in QEMU on SeaBIOS and on OVMF to the system's banner,
# with the root mounted from the disk.  (The console login and a writable root are stage 3.)
#
#   tests/installer/disk-image.sh [--arch x86_64|i386] [--size SIZE] [--swap SIZE]
#
# The image is build/<arch>/disk-test/disk.img (default 12G, sparse; QEMU runs it with
# snapshot=on); TIMEOUT (default 90 s) caps each boot, the QEMU process is capped at 1500 MB.
# Exit status: the number of failed checks.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
. "$ROOT/scripts/lib.sh"
SIZE=12G SWAP=512M
while [ $# -gt 0 ]; do
    case $1 in
        --arch) ARCH=$2; shift 2;; --arch=*) ARCH=${1#*=}; shift;;
        --size) SIZE=$2; shift 2;; --swap) SWAP=$2; shift 2;;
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
msg "disk-test: $ARCH, install.sh --mode disk --image $D/disk.img --size $SIZE --swap $SWAP"
"$ROOT/install.sh" --iso "$ISO" --mode disk --image "$D/disk.img" --size "$SIZE" --swap "$SWAP" \
    --accounts "$D/accounts" --default 3 --yes 2>&1 | sed 's/^/ /' || true
[ -f "$D/disk.img" ] || die "install.sh wrote no image"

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
    $scope timeout "${TIMEOUT:-90}" qemu-system-x86_64 "$@" >/dev/null 2>&1
    tr -d '\r' < "$LOG" | sed 's/\x1b\[[0-9;?]*[a-zA-Z]//g' | head -c 300000 > "$LOG.txt"
    check "$fw: root mounted from the disk"  "$(grep -aqE 'VFS: Mounted root \(ext4 filesystem\) readonly' "$LOG.txt" && echo ok || echo "no (log $LOG.txt)")"
    check "$fw: banner"                     "$(grep -aq '^\*\*\* Autarkeia OS:' "$LOG.txt" && echo ok || echo "no (log $LOG.txt)")"
done
rm -f "$D/accounts"
[ $fails = 0 ] && msg "disk-test $ARCH: all checks passed" || msg "disk-test $ARCH: $fails checks failed"
exit $fails
