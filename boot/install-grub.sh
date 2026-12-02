#!/bin/sh
# SPDX-License-Identifier: BSD-2-Clause
# install-grub.sh - the GRUB pieces of an installed system (docs/INSTALLER.md, "The GRUB
# pieces"), made from the host's GRUB into one directory, which boot/mkiso.sh puts on the ISO
# as /install/grub and the disk writers (the guest installer, install.sh --mode disk, the
# stage-1 test tests/installer/stage1-boot.sh) copy onto a disk:
#   mbr.bin        440 bytes: GRUB's boot.img for MBR bytes 0-439 (the partition table, bytes
#                  440-511, stays the disk's own), its core-image LBA set to 2048 and the
#                  boot drive taken from the BIOS, as grub-bios-setup writes them
#   core.img       GRUB's i386-pc core image for the BIOS boot partition (partition 1, always
#                  at LBA 2048), its first sector's block list pointing at LBA 2049
#   BOOTX64.EFI    the x86_64-efi image, BOOTIA32.EFI the i386-efi one (when the host has
#                  grub-efi-ia32-bin), for the ESP's removable-media path \EFI\BOOT
#   modules/<platform>/  the modules and lists normal loads later: the ESP's boot/grub/<platform>
#   early.cfg      the embedded configuration of all three: the ESP is the partition that has
#                  /autarkeia/installed, its boot/grub/grub.cfg the menu
#   grubx64.efi, grubia32.efi  the same EFI images for an ESP shared with another system
#                  (installer stage 6): everything of ours under EFI/autarkeia, so their
#                  embedded early-alongside.cfg looks for /EFI/autarkeia/installed and reads
#                  EFI/autarkeia/grub/grub.cfg; started by our own firmware boot entry
#   SHA256SUMS     of all of them
# No grub-bios-setup and no grub-install: those resolve the host's own disks.  The fields that
# grub-bios-setup patches are patched here (the layout puts partition 1 at LBA 2048 on every
# disk, so the blobs are the same for all), and checked.
# Usage: boot/install-grub.sh OUTDIR
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
. "$ROOT/scripts/lib.sh"
case ${1:-} in -h|--help) usage;; ''|-*) usage 2;; esac
D=$1
need_reset; need_tool grub-mkimage:grub-common sha256sum:coreutils od:coreutils
need_dir /usr/lib/grub/i386-pc:grub-pc-bin /usr/lib/grub/x86_64-efi:grub-efi-amd64-bin
need_done
rm -rf "$D" && mkdir -p "$D/modules"
cat > "$D/early.cfg" <<'CFG'
search --no-floppy --file --set=root /autarkeia/installed
set prefix=($root)/boot/grub
CFG
# the modules in the images: what finds and reads the ESP and starts normal mode; normal
# then loads the rest (linux, serial, all_video, smbios, regexp, ...) from modules/<platform>
MODS="part_gpt part_msdos fat search search_fs_file configfile normal echo"
grub-mkimage -O i386-pc -c "$D/early.cfg" -p /boot/grub -o "$D/core.img" biosdisk $MODS
grub-mkimage -O x86_64-efi -c "$D/early.cfg" -p /boot/grub -o "$D/BOOTX64.EFI" $MODS
cat > "$D/early-alongside.cfg" <<'CFG'
search --no-floppy --file --set=root /EFI/autarkeia/installed
set prefix=($root)/EFI/autarkeia/grub
CFG
grub-mkimage -O x86_64-efi -c "$D/early-alongside.cfg" -p /EFI/autarkeia/grub -o "$D/grubx64.efi" $MODS
platforms="i386-pc x86_64-efi"
if [ -d /usr/lib/grub/i386-efi ]; then
    grub-mkimage -O i386-efi -c "$D/early.cfg" -p /boot/grub -o "$D/BOOTIA32.EFI" $MODS
    grub-mkimage -O i386-efi -c "$D/early-alongside.cfg" -p /EFI/autarkeia/grub -o "$D/grubia32.efi" $MODS
    platforms="$platforms i386-efi"
else
    echo "   no /usr/lib/grub/i386-efi (grub-efi-ia32-bin): no BOOTIA32.EFI, 32-bit UEFI machines cannot boot the disk" >&2
fi
for p in $platforms; do
    mkdir -p "$D/modules/$p"
    cp /usr/lib/grub/$p/*.mod /usr/lib/grub/$p/*.lst "$D/modules/$p/"
done
# le64 N as printf octal escapes
le64() { n=$1; i=0; while [ $i -lt 8 ]; do printf '\\%03o' $((n & 255)); n=$((n >> 8)); i=$((i + 1)); done; }
# boot.img: the core image's LBA (GRUB_BOOT_MACHINE_KERNEL_SECTOR, 0x5c), boot drive 0xff (use
# the one the BIOS passes in DL, 0x64), and the drive check's jump (0x66) replaced by two NOPs,
# the workaround grub-bios-setup enables on hard disks for BIOSes that pass 0x00/0x01
dd if=/usr/lib/grub/i386-pc/boot.img of="$D/mbr.bin" bs=440 count=1 status=none
printf "$(le64 2048)" | dd of="$D/mbr.bin" bs=1 seek=$((0x5c)) conv=notrunc status=none
printf '\377' | dd of="$D/mbr.bin" bs=1 seek=$((0x64)) conv=notrunc status=none
printf '\220\220' | dd of="$D/mbr.bin" bs=1 seek=$((0x66)) conv=notrunc status=none
# core.img: diskboot's first block-list entry (start le64, length le16, segment le16, the last
# 12 bytes of the first sector) gives the rest of the image from LBA 2 when it sits right after
# the MBR; in the BIOS boot partition it starts at 2049
bl=$(dd if="$D/core.img" bs=1 skip=500 count=12 status=none | od -An -tu1 | tr -s ' \n' ' ')
set -- $bl
nsec=$((($(stat -c %s "$D/core.img") + 511) / 512))
[ "$1" = 2 ] && [ "$((${12} * 256 + ${11}))" = $((0x820)) ] \
    || die "core.img's block list is not GRUB 2's diskboot (start $1, segment ${12} ${11}): GRUB version not supported"
[ "$((${10} * 256 + $9))" = $((nsec - 1)) ] || die "core.img's block list has $((${10} * 256 + $9)) sectors, the image $((nsec - 1)) after the first"
printf "$(le64 2049)" | dd of="$D/core.img" bs=1 seek=500 conv=notrunc status=none
# the checks the installer repeats before writing (docs/INSTALLER.md)
v=$(dd if="$D/mbr.bin" bs=1 skip=$((0x5c)) count=8 status=none | od -An -tu8 | tr -d ' ')
[ "$v" = 2048 ] || die "mbr.bin: core-image LBA $v, not 2048"
v=$(dd if="$D/core.img" bs=1 skip=500 count=8 status=none | od -An -tu8 | tr -d ' ')
[ "$v" = 2049 ] || die "core.img: block list starts at $v, not 2049"
[ "$nsec" -le 2048 ] || die "core.img is $nsec sectors, more than the 1 MiB BIOS boot partition"
(cd "$D" && find . -type f ! -name SHA256SUMS | sed 's|^\./||' | sort | xargs sha256sum > SHA256SUMS)
echo "   GRUB pieces in $D: mbr.bin, core.img ($nsec sectors), $(cd "$D" && ls *.EFI | tr '\n' ' ')modules for $platforms ($(du -sh "$D" | cut -f1))"
