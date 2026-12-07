#!/bin/sh
# SPDX-License-Identifier: BSD-2-Clause
# write-disk.sh - write an installed Autarkeia OS from a built ISO onto a whole drive or into a
# disk image file (docs/INSTALLER.md, stage 2: the host side of the installer; install.sh
# --mode disk asks the questions and runs it).  The layout of docs/INSTALLER.md, "Disk layout":
# GPT with a protective MBR carrying GRUB's boot code; 1 the 1 MiB BIOS boot partition at LBA
# 2048 (core.img), 2 the 256 MiB ESP (FAT32, AUTARKEIA), 3 the swap partition when --swap is
# given, then the root (ext4, autarkeia) over the rest.  The payload is the ISO's: the system
# image, the self-hosting image on top (unless --no-selfhost), its /firmware as /lib/firmware
# (unless --no-firmware), /install/grub (the boot pieces of boot/install-grub.sh, checked
# against their SHA256SUMS) and /install/repo.bundle as /usr/src/autarkeia.  The system files
# come from boot/install/*.in (the same templates as the guest installer's): root's new
# password and the user's account replace the live image's demo accounts.
#
# The root file system is made as a file under fakeroot (the images' owners, modes, setuid
# bits and device nodes, without root); a disk image needs no root at all.  On a drive the
# file is written compact and grown to the partition with resize2fs, the rest goes with dd
# (sudo).  Afterwards everything written is read back and compared, and the root is checked
# with e2fsck -fn.
#
# Usage: boot/write-disk.sh --iso ISO (--image FILE --size SIZE | --device /dev/sdX)
#                           --accounts FILE [--hostname NAME] [--swap SIZE] [--default N]
#                           [--no-selfhost] [--no-firmware]
#   --image FILE --size SIZE  a new disk image file (sparse; SIZE like 12G, 1024-based)
#   --device DEV  the whole drive (install.sh does the choosing, the checks and the confirming)
#   --accounts FILE  key=value lines: user=NAME, root_hash=HASH, user_hash=HASH, the hashes
#                 crypt SHA-512 ("$6$...", openssl passwd -6); no plain passwords anywhere
#   --hostname NAME  (default autarkeia)   --swap SIZE  a swap partition (default none)
#   --default N   the GRUB menu's default entry: 0 graphical login (default), 1 graphical mode
#                 without a login, 2 text console, 3 text console with the serial port first
# Exit status 0 when the disk was written and verified.
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
. "$ROOT/scripts/lib.sh"
iso= image= size= dev= accounts= hostname=autarkeia swap= default=0 selfhost=1 firmware=1
while [ $# -gt 0 ]; do
    case $1 in
        --iso) iso=$2; shift 2;; --image) image=$2; shift 2;; --size) size=$2; shift 2;;
        --device) dev=$2; shift 2;; --accounts) accounts=$2; shift 2;;
        --hostname) hostname=$2; shift 2;; --swap) swap=$2; shift 2;; --default) default=$2; shift 2;;
        --no-selfhost) selfhost=; shift;; --no-firmware) firmware=; shift;;
        -h|--help) usage;;
        *) echo "unknown option: $1" >&2; usage 2;;
    esac
done
[ -f "$iso" ] || die "--iso: no such ISO: '$iso'"
[ -n "$image" ] || [ -n "$dev" ] || die "--image FILE --size SIZE or --device DEV"
[ -z "$image" ] || [ -z "$dev" ] || die "--image and --device exclude each other"
[ -z "$image" ] || [ -n "$size" ] || die "--image needs --size"
[ -f "$accounts" ] || die "--accounts: no such file: '$accounts'"
case $default in [0-3]) ;; *) die "--default: '$default' is not 0-3";; esac
case $hostname in ''|-*|*[!a-zA-Z0-9-]*) die "--hostname: '$hostname' is not letters, digits and -";; esac
[ ${#hostname} -le 63 ] || die "--hostname: longer than 63 characters"
need_reset; need_tool xorriso sfdisk:fdisk mkfs.vfat:dosfstools mmd:mtools mcopy:mtools mkswap:util-linux \
    mkfs.ext4:e2fsprogs debugfs:e2fsprogs e2fsck:e2fsprogs resize2fs:e2fsprogs fakeroot cpio gzip git \
    sha256sum:coreutils numfmt:coreutils cmp:diffutils
[ -z "$dev" ] || [ "$(id -u)" = 0 ] || need_tool sudo
need_done
SUDO=; [ -z "$dev" ] || [ "$(id -u)" = 0 ] || SUDO=sudo
MiB=1048576

# ---- the accounts ----------------------------------------------------------------------
acct() { sed -n "s/^$1=//p" "$accounts" | head -1; }
user=$(acct user); root_hash=$(acct root_hash); user_hash=$(acct user_hash)
printf '%s' "$user" | grep -qE '^[a-z_][a-z0-9_-]{0,31}$' || die "accounts: user '$user' is not a login name (a-z, 0-9, _ and -, at most 32)"
case $user in root|tty|audio|video|input|daemon|bin|sys|nobody|ada|grace|dennis)
    die "accounts: '$user' is a system name or one of the live image's demo accounts";; esac
for h in "$root_hash" "$user_hash"; do
    printf '%s' "$h" | grep -qE '^\$6\$[./A-Za-z0-9]{1,16}\$[./A-Za-z0-9]{86}$' || die "accounts: a hash is not crypt SHA-512 (\$6\$salt\$...; openssl passwd -6)"
done
# none of the live image's published passwords (nor an empty one): the hash with its own salt
need_reset; need_tool openssl; need_done
for h in "$root_hash" "$user_hash"; do
    salt=$(echo "$h" | cut -d'$' -f3)
    for pw in '' lovelace hopper ritchie; do
        [ "$(printf '%s' "$pw" | openssl passwd -6 -salt "$salt" -stdin)" != "$h" ] || die "accounts: a password is empty or one of the live image's published ones"
    done
done

work=$(mktemp -d "$BUILD/write-disk.XXXXXX")
cleanup() { [ -z "$work" ] || { chmod -R u+w "$work" 2>/dev/null; rm -rf -- "$work"; }; }
trap cleanup EXIT; trap 'exit 130' INT; trap 'exit 143' TERM HUP

# ---- the payload -----------------------------------------------------------------------
msg "payload from ${iso#$ROOT/}"
P=$work/iso; mkdir -p "$P"
has() { xorriso -indev "$iso" -find "$1" -maxdepth 0 2>/dev/null | grep -q .; }
set -- -extract /boot/bzImage "$P/bzImage" -extract /boot/initramfs.cpio.gz "$P/initramfs.cpio.gz" \
    -extract /install "$P/install"
if [ -n "$selfhost" ]; then
    has /boot/initramfs-selfhost.cpio || die "the ISO has no self-hosting image (scripts/build.sh selfhost, then the ISO again), or use --no-selfhost"
    set -- "$@" -extract /boot/initramfs-selfhost.cpio "$P/initramfs-selfhost.cpio"
fi
if [ -n "$firmware" ]; then
    if has /firmware; then set -- "$@" -extract /firmware "$P/firmware"
    else echo "   the ISO has no /firmware (scripts/build.sh firmware): the disk gets none" >&2; firmware=; fi
fi
xorriso -osirrox on -indev "$iso" "$@" >"$work/xorriso.log" 2>&1 || { tail -5 "$work/xorriso.log"; die "xorriso could not extract the payload"; }
chmod -R u+w "$P"
G=$P/install/grub
[ -f "$G/SHA256SUMS" ] && [ -f "$P/install/repo.bundle" ] || die "the ISO has no /install (boot/mkiso.sh from this repository makes it)"
(cd "$G" && sha256sum -c --quiet SHA256SUMS) || die "the ISO's GRUB pieces do not match their SHA256SUMS"
commit=$(git bundle list-heads "$P/install/repo.bundle" HEAD 2>/dev/null | cut -d' ' -f1)
[ -n "$commit" ] || die "the ISO's repo.bundle has no HEAD"
# the working copy's changes the ISO was built from (boot/mkiso.sh), when there were any
working=$(git bundle list-heads "$P/install/repo.bundle" refs/autarkeia/working 2>/dev/null | cut -d' ' -f1)

# ---- sizes and layout (sectors of 512 bytes) ------------------------------------------
if [ -n "$image" ]; then
    disk_bytes=$(numfmt --from=iec "$size") || die "--size: '$size' is not a size"
else
    dev=$(readlink -f "$dev"); [ -b "$dev" ] || die "$dev is not a block device"
    disk_bytes=$(lsblk -d -n -b -o SIZE "$dev")
fi
swap_bytes=0; [ -z "$swap" ] || swap_bytes=$(numfmt --from=iec "$swap") || die "--swap: '$swap' is not a size"
min=$((10 * 1024 * MiB)); [ -n "$selfhost" ] || min=$((4 * 1024 * MiB))
[ "$disk_bytes" -ge $((min + swap_bytes)) ] || die "the disk ($(numfmt --to=iec-i --suffix=B "$disk_bytes")) is smaller than $(numfmt --to=iec-i --suffix=B $((min + swap_bytes)))${selfhost:+ (4 GiB with --no-selfhost)}"
ESP_START=4096; ESP_SECT=$((256 * 2048))
SWAP_START=$((ESP_START + ESP_SECT)); SWAP_SECT=$(( (swap_bytes / MiB) * 2048 ))
ROOT_START=$((SWAP_START + SWAP_SECT))
# the backup GPT takes the last 33 sectors; the root ends on a MiB boundary before them
ROOT_SECT=$(( ((disk_bytes / 512 - 34 - ROOT_START) / 2048) * 2048 ))
rootn=3; [ "$SWAP_SECT" = 0 ] || rootn=4

# ---- partition table, MBR boot code, core.img -----------------------------------------
if [ -n "$image" ]; then
    rm -f "$image"; truncate -s "$disk_bytes" "$image"; D=$image
    msg "disk image $image: $(numfmt --to=iec-i --suffix=B "$disk_bytes") (sparse)"
else
    D=$dev
    msg "drive $dev: $(numfmt --to=iec-i --suffix=B "$disk_bytes")"
    $SUDO wipefs -a -q "$dev" >/dev/null 2>&1 || die "wipefs $dev failed"
fi
# the root's partition type is the architecture's (the image's busybox: ELF class byte 4)
gzip -dc "$P/initramfs.cpio.gz" | (cd "$work" && cpio -id --quiet --no-absolute-filenames bin/busybox 2>/dev/null) || true
case $(od -An -tu1 -j4 -N1 "$work/bin/busybox" 2>/dev/null | tr -d ' ') in
    2) arch=x86_64; ROOTTYPE=4F68BCE3-E8CD-4DB1-96E7-FBCAF984B709;;
    1) arch=i386;   ROOTTYPE=44479540-F297-41B2-9AF7-D131D5F0458A;;
    *) die "cannot tell the image's architecture (no bin/busybox in initramfs.cpio.gz)";;
esac
{
    echo "label: gpt"
    echo "start=2048, size=2048, type=21686148-6449-6E6F-744E-656564454649, name=\"BIOS boot\""
    echo "start=$ESP_START, size=$ESP_SECT, type=C12A7328-F81F-11D2-BA4B-00A0C93EC93B, name=\"EFI System\""
    [ "$SWAP_SECT" = 0 ] || echo "start=$SWAP_START, size=$SWAP_SECT, type=0657FD6D-A4AB-43C4-84E5-0933C84B4F4F, name=\"swap\""
    echo "start=$ROOT_START, size=$ROOT_SECT, type=$ROOTTYPE, name=\"autarkeia\""
} > "$work/layout"
$SUDO sfdisk -q --wipe always "$D" < "$work/layout" >/dev/null || die "sfdisk $D failed"
esp_uuid=$($SUDO sfdisk --part-uuid "$D" 2 | tr A-Z a-z)
root_uuid=$($SUDO sfdisk --part-uuid "$D" $rootn | tr A-Z a-z)
swap_uuid=; [ "$SWAP_SECT" = 0 ] || swap_uuid=$($SUDO sfdisk --part-uuid "$D" 3 | tr A-Z a-z)
disk_guid=$($SUDO sfdisk --disk-id "$D" | tr A-Z a-z)
echo "   GPT $disk_guid: BIOS boot, ESP $esp_uuid,${swap_uuid:+ swap $swap_uuid ($(numfmt --to=iec-i --suffix=B "$swap_bytes")),} root $root_uuid ($(numfmt --to=iec-i --suffix=B $((ROOT_SECT * 512))), $arch)"
# write SRC at sector N of the disk (an image: holes stay holes)
put() {
    if [ -n "$image" ]; then dd if="$1" of="$D" bs=1M oflag=seek_bytes seek=$(($2 * 512)) conv=notrunc,sparse status=none
    else $SUDO dd if="$1" of="$D" bs=4M oflag=seek_bytes seek=$(($2 * 512)) conv=notrunc,fsync status=none; fi
}
# MBR bytes 0-439 only: 440-511 are the disk signature and the protective partition table
$SUDO dd if="$G/mbr.bin" of="$D" bs=440 count=1 conv=notrunc status=none
put "$G/core.img" 2048

# ---- the ESP ---------------------------------------------------------------------------
msg "ESP: FAT32 AUTARKEIA, GRUB (BIOS modules, BOOTX64.EFI$( [ -f "$G/BOOTIA32.EFI" ] && echo ', BOOTIA32.EFI')), the kernel, grub.cfg"
fill() { # fill TEMPLATE: the template with every @NAME@ replaced; lines that were only an empty @NAME@ dropped
    sed -e "/^@[A-Z_]*@\$/{s/^@SWAP_LINE@\$/$SWAP_LINE_ESC/;/^\$/d}" \
        -e "s|@ROOT_PARTUUID@|$root_uuid|g; s|@ESP_PARTUUID@|$esp_uuid|g; s|@DEFAULT@|$default|g" \
        -e "s|@HOSTNAME@|$hostname|g; s|@USER@|$user|g; s|@USER_UID@|1000|g; s|@DAYS@|$(( $(date +%s) / 86400 ))|g" \
        -e "s|@ROOT_HASH@|$root_hash|g; s|@USER_HASH@|$user_hash|g; s|@DATE@|$(date -u +%Y-%m-%dT%H:%M:%SZ)|g" \
        -e "s|@VERSION@|$version|g; s|@DISK_GUID@|$disk_guid|g; s|@COMMIT@|$commit|g; s|@WORKING@|$working|g; s|@WRITER@|$writer|g" \
        -e "s|@KERNEL@|/boot/bzImage|g; s|@LAYOUT@|whole-disk|g" \
        "$ROOT/boot/install/$1"
}
writer="install.sh --mode disk ($(basename "$iso"))"
SWAP_LINE_ESC=; [ -z "$swap_uuid" ] || SWAP_LINE_ESC="PARTUUID=$swap_uuid  none       swap  sw                          0 0"
version=
E=$work/esp.img; truncate -s $((ESP_SECT * 512)) "$E"
mkfs.vfat -F 32 -n AUTARKEIA "$E" >/dev/null || die "mkfs.vfat failed"
export MTOOLS_SKIP_CHECK=1
mmd -i "$E" ::/EFI ::/EFI/BOOT ::/boot ::/boot/grub ::/autarkeia
for e in BOOTX64.EFI BOOTIA32.EFI; do [ ! -f "$G/$e" ] || mcopy -i "$E" "$G/$e" ::/EFI/BOOT/$e; done
for p in "$G"/modules/*; do mcopy -s -i "$E" "$p" ::/boot/grub/; done
mcopy -i "$E" "$P/bzImage" ::/boot/bzImage
fill grub.cfg.in > "$work/grub.cfg"; mcopy -i "$E" "$work/grub.cfg" ::/boot/grub/grub.cfg
echo "$disk_guid" > "$work/installed"; mcopy -i "$E" "$work/installed" ::/autarkeia/installed
put "$E" $ESP_START

# ---- swap ------------------------------------------------------------------------------
if [ -n "$swap_uuid" ]; then
    if [ -n "$image" ]; then
        truncate -s $((SWAP_SECT * 512)) "$work/swap.img"; mkswap -q -L swap "$work/swap.img" >/dev/null
        put "$work/swap.img" $SWAP_START; rm -f "$work/swap.img"
    else
        swdev=$(lsblk -n -r -o PARTUUID,PATH "$dev" | awk -v u="$swap_uuid" 'tolower($1) == u { print $2 }')
        [ -b "$swdev" ] || die "the swap partition of $dev did not appear"
        $SUDO mkswap -q -L swap "$swdev" >/dev/null
    fi
fi

# ---- the root --------------------------------------------------------------------------
msg "root: the system image${selfhost:+, the self-hosting image}${firmware:+, the firmware}, the system files, the accounts (fakeroot)"
R=$work/root
mkdir -p "$R"
version=$(gzip -dc "$P/initramfs.cpio.gz" | (cd "$work" && cpio -i --quiet --to-stdout etc/os-release 2>/dev/null) | sed -n 's/^VERSION="\{0,1\}\([^"]*\)"\{0,1\}$/\1/p')
for t in passwd group shadow fstab installed; do fill $t.in > "$work/$t"; done
printf '%s\n' "$hostname" > "$work/hostname"
# compact for a drive (grown there by resize2fs), the whole partition for an image (sparse)
cat > "$work/populate.sh" <<EOF
set -e
umask 022
cd "$R"
gzip -dc "$P/initramfs.cpio.gz" | cpio -idm --quiet --no-absolute-filenames
${selfhost:+cpio -idmu --quiet --no-absolute-filenames < "$P/initramfs-selfhost.cpio"}
if [ -n "$firmware" ]; then mkdir -p lib/firmware; cp -a "$P/firmware/." lib/firmware/; rm -f lib/firmware/.id; fi
# the user's home from the demo accounts' skeleton (the desktop folder), the demo accounts gone
mkdir -p "home/$user"
[ ! -d home/ada/Desktop ] || cp -a home/ada/Desktop "home/$user/"
rm -rf home/ada home/grace home/dennis
chown -R 1000:1000 "home/$user"; chmod 0755 "home/$user"
cp "$work/passwd" etc/passwd; cp "$work/group" etc/group; cp "$work/shadow" etc/shadow
cp "$work/fstab" etc/fstab; cp "$work/hostname" etc/hostname; cp "$work/installed" etc/autarkeia-installed
chown 0:0 etc/passwd etc/group etc/shadow etc/fstab etc/hostname etc/autarkeia-installed
chmod 0644 etc/passwd etc/group etc/fstab etc/hostname etc/autarkeia-installed; chmod 0600 etc/shadow
mkdir -p boot/efi
if [ -n "$selfhost" ]; then
    mkdir -p usr/src
    git clone -q --no-hardlinks "$P/install/repo.bundle" usr/src/autarkeia
    git -C usr/src/autarkeia remote set-url origin https://github.com/endotermic/tinycc-os-kernel
    git -C usr/src/autarkeia -c advice.detachedHead=false checkout -q "$commit"
    if [ -n "$working" ]; then
        git -C usr/src/autarkeia fetch -q "$P/install/repo.bundle" refs/autarkeia/working
        git -C usr/src/autarkeia restore --source="$working" --worktree -- .
    fi
    chown -R 0:0 usr/src/autarkeia
fi
need=\$(du -s -B1M . | cut -f1)
if [ -n "$image" ]; then sz=$((ROOT_SECT / 2048)); else sz=\$((need + need / 4 + 512)); fi
[ \$sz -le $((ROOT_SECT / 2048)) ] || { echo "the system (\$need MiB) does not fit the root partition" >&2; exit 1; }
truncate -s \${sz}M "$work/root.img"
mkfs.ext4 -q -L autarkeia -E root_owner=0:0 -d . "$work/root.img"
echo "\$need" > "$work/need"
EOF
fakeroot sh "$work/populate.sh" || die "making the root file system failed"
e2fsck -fn "$work/root.img" >"$work/e2fsck.log" 2>&1 || { tail -5 "$work/e2fsck.log"; die "the new root file system has errors"; }
echo "   $(cat "$work/need") MiB of files, e2fsck clean"
rm -rf "$R"
if [ -n "$image" ]; then
    put "$work/root.img" $ROOT_START
else
    put "$work/root.img" $ROOT_START
    rootdev=$(lsblk -n -r -o PARTUUID,PATH "$dev" | awk -v u="$root_uuid" 'tolower($1) == u { print $2 }')
    [ -b "$rootdev" ] || die "the root partition of $dev did not appear"
    $SUDO e2fsck -fy "$rootdev" >/dev/null 2>&1 || true
    $SUDO resize2fs "$rootdev" >"$work/resize.log" 2>&1 || { tail -3 "$work/resize.log"; die "resize2fs $rootdev failed"; }
fi

# ---- verify ----------------------------------------------------------------------------
msg "verifying"
# read COUNT bytes at sector N of the disk
get() { $SUDO dd if="$D" bs=1M iflag=skip_bytes,count_bytes skip=$(($1 * 512)) count="$2" status=none; }
bad=
get 0 440 | cmp -s - "$G/mbr.bin" || { echo "error: the MBR boot code differs" >&2; bad=1; }
get 2048 "$(stat -c %s "$G/core.img")" | cmp -s - "$G/core.img" || { echo "error: core.img differs" >&2; bad=1; }
get $ESP_START $((ESP_SECT * 512)) > "$work/esp.back"
for f in boot/bzImage:"$P/bzImage" boot/grub/grub.cfg:"$work/grub.cfg" EFI/BOOT/BOOTX64.EFI:"$G/BOOTX64.EFI"; do
    mcopy -n -i "$work/esp.back" "::/${f%%:*}" "$work/cmp" 2>/dev/null && cmp -s "$work/cmp" "${f#*:}" \
        || { echo "error: ${f%%:*} on the ESP differs" >&2; bad=1; }
done
rm -f "$work/esp.back" "$work/cmp"
if [ -n "$image" ]; then
    get $ROOT_START $((ROOT_SECT * 512)) | cmp -s - "$work/root.img" || { echo "error: the root file system differs" >&2; bad=1; }
else
    $SUDO e2fsck -fn "$rootdev" >"$work/e2fsck.log" 2>&1 || { tail -5 "$work/e2fsck.log"; echo "error: e2fsck $rootdev" >&2; bad=1; }
fi
[ -z "$bad" ] || die "verification failed"
msg "done: Autarkeia OS ${version:-?} ($arch, commit $(echo "$commit" | cut -c1-12)) for $user on ${image:-$dev}; root PARTUUID=$root_uuid"
