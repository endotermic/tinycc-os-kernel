#!/bin/sh
# SPDX-License-Identifier: BSD-2-Clause
# tests/installer/stage1-boot.sh: installer stage 1's boot test (docs/INSTALLER.md): the GRUB
# pieces of boot/install-grub.sh and a hand-made ext4 root on a sparse disk image with the
# installed system's layout, booted in QEMU on SeaBIOS or OVMF to the system's banner.  It
# proves the boot chain before any installer code exists.
#
#   tests/installer/stage1-boot.sh [--arch x86_64|i386] [--firmware bios|efi]
#
# The disk (build/<arch>/stage1-test/disk.img, 1.3 GB sparse; QEMU runs it with snapshot=on):
# GPT with a protective MBR whose boot code is mbr.bin; partition 1 the 1 MiB BIOS boot
# partition at LBA 2048 with core.img; partition 2 the 256 MiB ESP (FAT32, AUTARKEIA) with
# EFI/BOOT/BOOTX64.EFI and BOOTIA32.EFI, boot/grub/grub.cfg and the modules, boot/bzImage and
# the marker /autarkeia/installed the GRUB images search for; partition 3 the root (ext4,
# autarkeia, 1 GiB here), out/<arch>/initramfs.cpio.gz unpacked into it with the host's
# mkfs.ext4 -d (owned by the user who ran the test: enough for the banner; the real writers
# set root ownership).  grub.cfg boots root=PARTUUID=<partition 3> ro rootwait, with no initrd.
# The run is capped at TIMEOUT seconds (default 90) and the QEMU process at 1500 MB; the
# serial log is build/<arch>/stage1-test/serial-<firmware>.log.
# Exit status 0 when GRUB's menu and the system's banner were seen.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
. "$ROOT/scripts/lib.sh"
FW=bios
while [ $# -gt 0 ]; do
    case $1 in
        --arch) ARCH=$2; shift 2;;
        --arch=*) ARCH=${1#--arch=}; shift;;
        --firmware) FW=$2; shift 2;;
        --firmware=*) FW=${1#--firmware=}; shift;;
        -h|--help) sed -n '3,21p' "$0" | sed 's/^# \{0,1\}//'; exit 0;;
        *) die "unknown argument '$1' (see the header of $0)";;
    esac
done
ARCH=${ARCH:-x86_64}
case $ARCH in
    x86_64) QEMU=qemu-system-x86_64; ROOTTYPE=4F68BCE3-E8CD-4DB1-96E7-FBCAF984B709;;
    i386)   QEMU=qemu-system-i386;   ROOTTYPE=44479540-F297-41B2-9AF7-D131D5F0458A;;
    *) die "--arch $ARCH: x86_64 or i386";;
esac
case $FW in bios|efi) ;; *) die "--firmware $FW: bios or efi";; esac
need_reset; need_qemu "$ARCH"; need_tool sfdisk:fdisk mkfs.vfat:dosfstools mmd:mtools mcopy:mtools \
    mkfs.ext4:e2fsprogs cpio gzip; need_done
B=$BUILD/$ARCH; O=$OUT/$ARCH; D=$B/stage1-test
[ -f "$O/bzImage" ] && [ -f "$O/initramfs.cpio.gz" ] || die "no $O/bzImage or initramfs.cpio.gz: scripts/build.sh --arch $ARCH first"
if [ $FW = efi ]; then
    # OVMF of the architecture: the 64-bit firmware boots BOOTX64.EFI, the 32-bit one
    # (Debian's ovmf-ia32) BOOTIA32.EFI
    code=; vars=
    for f in ${OVMF:-} $( [ $ARCH = i386 ] && echo /usr/share/OVMF/OVMF32_CODE_4M.secboot.fd /usr/share/OVMF/OVMF32_CODE_4M.fd || echo /usr/share/OVMF/OVMF_CODE_4M.fd /usr/share/OVMF/OVMF_CODE.fd ); do
        [ -f "$f" ] && { code=$f; break; }
    done
    # no 32-bit OVMF: an i386 system on a 64-bit UEFI PC, the other real case (BOOTX64.EFI's
    # GRUB loads the 32-bit kernel), on the 64-bit firmware and emulator
    if [ -z "$code" ] && [ $ARCH = i386 ]; then
        for f in /usr/share/OVMF/OVMF_CODE_4M.fd /usr/share/OVMF/OVMF_CODE.fd; do [ -f "$f" ] && { code=$f; break; }; done
        [ -z "$code" ] || { QEMU=qemu-system-x86_64; echo "   no 32-bit OVMF (ovmf-ia32): the i386 system on the 64-bit firmware (BOOTX64.EFI)"; }
    fi
    [ -n "$code" ] || die "no OVMF firmware for $ARCH (apt install ovmf$( [ $ARCH = i386 ] && echo ' ovmf-ia32'), or OVMF=/path/to/CODE.fd)"
    vars=$(echo "$code" | sed 's/CODE/VARS/; s/\.secboot//')
    [ -f "$vars" ] || die "no $vars next to $code"
fi
mkdir -p "$D"
TMPDIR=${TMPDIR:-$BUILD/qemu-tmp}; mkdir -p "$TMPDIR"; export TMPDIR

msg "stage1-test: $ARCH, $FW: GRUB pieces"
sh "$ROOT/boot/install-grub.sh" "$D/grub" | sed 's/^/ /'
G=$D/grub

# the disk: GPT, partitions at fixed places (1 MiB alignment), sizes in sectors
ESP_SECT=$((256 * 2048)); ROOT_SECT=$((1024 * 2048))
DISK_SECT=$((2048 + 2048 + ESP_SECT + ROOT_SECT + 2048))
rm -f "$D/disk.img" "$D/esp.img" "$D/root.img"
truncate -s $((DISK_SECT * 512)) "$D/disk.img"
sfdisk -q "$D/disk.img" <<EOF || die "sfdisk failed"
label: gpt
start=2048, size=2048, type=21686148-6449-6E6F-744E-656564454649, name="BIOS boot"
start=4096, size=$ESP_SECT, type=C12A7328-F81F-11D2-BA4B-00A0C93EC93B, name="EFI System"
start=$((4096 + ESP_SECT)), size=$ROOT_SECT, type=$ROOTTYPE, name="autarkeia"
EOF
uuid=$(sfdisk --part-uuid "$D/disk.img" 3 | tr 'A-Z' 'a-z')
[ -n "$uuid" ] || die "no PARTUUID of partition 3"
# MBR bytes 0-439: GRUB's boot code; 440-511 (disk signature and the protective partition
# table) stay sfdisk's
dd if="$G/mbr.bin" of="$D/disk.img" bs=440 count=1 conv=notrunc status=none
dd if="$G/core.img" of="$D/disk.img" bs=512 seek=2048 conv=notrunc status=none

msg "stage1-test: ESP (FAT32, AUTARKEIA) and root (ext4, PARTUUID=$uuid)"
truncate -s $((ESP_SECT * 512)) "$D/esp.img"
mkfs.vfat -F 32 -n AUTARKEIA "$D/esp.img" >/dev/null
export MTOOLS_SKIP_CHECK=1
mmd -i "$D/esp.img" ::/EFI ::/EFI/BOOT ::/boot ::/boot/grub ::/autarkeia
for e in BOOTX64.EFI BOOTIA32.EFI; do [ ! -f "$G/$e" ] || mcopy -i "$D/esp.img" "$G/$e" ::/EFI/BOOT/$e; done
for p in "$G"/modules/*; do mcopy -s -i "$D/esp.img" "$p" ::/boot/grub/; done
mcopy -i "$D/esp.img" "$O/bzImage" ::/boot/bzImage
echo "stage1-test $(date -u +%Y-%m-%dT%H:%M:%SZ)" > "$D/installed"
mcopy -i "$D/esp.img" "$D/installed" ::/autarkeia/installed
cat > "$D/grub.cfg" <<EOF
serial --unit=0 --speed=115200
terminal_input serial console
terminal_output serial console
set default=0
set timeout=1
menuentry "Autarkeia OS (installed: text console, serial first)" {
    echo "stage1-test: GRUB read grub.cfg from the ESP, loading Linux ..."
    linux /boot/bzImage root=PARTUUID=$uuid rootfstype=ext4 ro rootwait init=/init console=tty0 console=ttyS0
}
EOF
mcopy -i "$D/esp.img" "$D/grub.cfg" ::/boot/grub/grub.cfg
dd if="$D/esp.img" of="$D/disk.img" bs=512 seek=4096 conv=notrunc,sparse status=none
# the root: the busybox image unpacked (its device nodes cannot be made without root: the
# kernel's devtmpfs gives /dev), as a file system image
rm -rf "$D/rootdir" && mkdir -p "$D/rootdir"
(cd "$D/rootdir" && gzip -dc "$O/initramfs.cpio.gz" | cpio -id --quiet --no-absolute-filenames 2>/dev/null) || true
[ -f "$D/rootdir/init" ] || die "unpacking $O/initramfs.cpio.gz gave no /init"
truncate -s $((ROOT_SECT * 512)) "$D/root.img"
mkfs.ext4 -q -L autarkeia -d "$D/rootdir" "$D/root.img" || die "mkfs.ext4 -d failed"
dd if="$D/root.img" of="$D/disk.img" bs=512 seek=$((4096 + ESP_SECT)) conv=notrunc,sparse status=none
rm -rf "$D/rootdir" "$D/esp.img" "$D/root.img"

LOG=$D/serial-$FW.log; rm -f "$LOG"
scope=
if command -v systemd-run >/dev/null 2>&1 && systemd-run --user --scope -q true 2>/dev/null; then
    scope="systemd-run --user --scope -q -E TMPDIR=$TMPDIR -p MemoryMax=1500M --"
fi
set -- -m 512 -display none -monitor none -serial file:"$LOG" -no-reboot -net none \
    -drive file="$D/disk.img",format=raw,snapshot=on
if [ $FW = efi ]; then
    cp "$vars" "$D/vars.fd"
    set -- -machine q35,accel=kvm:tcg -drive if=pflash,format=raw,readonly=on,file="$code" \
        -drive if=pflash,format=raw,file="$D/vars.fd" "$@"
else
    set -- -machine pc,accel=kvm:tcg "$@"
fi
msg "stage1-test: booting the disk on $( [ $FW = efi ] && echo "OVMF ($(basename "$code"))" || echo SeaBIOS ), ${TIMEOUT:-90} s at most (log: $LOG)"
$scope timeout "${TIMEOUT:-90}" "$QEMU" "$@" >/dev/null 2>&1 &
pid=$!
# stop as soon as the banner is there
i=0; while [ $i -lt "${TIMEOUT:-90}" ] && kill -0 $pid 2>/dev/null; do
    grep -aq '^\*\*\* Autarkeia OS:' "$LOG" 2>/dev/null && { sleep 2; break; }
    sleep 1; i=$((i + 1))
done
kill $pid 2>/dev/null; wait $pid 2>/dev/null
tr -d '\r' < "$LOG" | sed 's/\x1b\[[0-9;?]*[a-zA-Z]//g' | head -c 300000 > "$LOG.txt"
grub=$(grep -ac 'stage1-test: GRUB read grub.cfg' "$LOG.txt")
banner=$(grep -a -m1 '^\*\*\* Autarkeia OS:' "$LOG.txt")
rootl=$(grep -a -m1 -E 'VFS: Mounted root|EXT4-fs \([a-z0-9]+\): mounted' "$LOG.txt")
echo "   GRUB menu from the ESP: $( [ "$grub" -gt 0 ] && echo yes || echo NO )"
echo "   root mounted:           ${rootl:-NO}"
echo "   banner:                 ${banner:-NO}"
[ "$grub" -gt 0 ] && [ -n "$banner" ] || { echo "   FAILED (log: $LOG.txt)"; exit 1; }
echo "   stage1-test $ARCH $FW: ok"
