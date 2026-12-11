# Hard disk installer: the plan

Status: planned (2026-11-27), nothing built yet.  Mark a stage done here when it is built and
verified, the way docs/HARDWARE.md tracks the driver groups.

The goal: boot the ISO (or a USB stick made by `install.sh`), choose "Install to a hard disk",
and afterwards the machine boots Autarkeia OS from its internal disk (SATA, NVMe, eMMC/SD, USB
disk) with no medium attached, on BIOS and UEFI machines, x86_64 and i386.  The installed system
keeps its root file system, its accounts and `/home` across reboots, can rebuild itself (the
self-hosting tree is installed), and can sync its sources with the upstream repositories (git).
The same disk can also be written from a Linux host: `install.sh --mode disk`.

## Decisions (2026-11-27)

1. **The published default passwords are replaced during the install, always.**  The image's
   root password and the demo accounts (ada, grace, dennis) are public; an installed system never
   keeps them.  The installer asks for a new root password and for the user's own account (name
   and password); the demo accounts are not installed.  There is no "keep" option, and the
   automatic test mode takes its passwords from a config file on the marked test disk, never from
   the image or the kernel command line.
2. **ext4 is the root file system from the first release of the installer.**  e2fsprogs
   (`mke2fs`, `e2fsck`, `tune2fs`) is built with tcc before the installer (stage 1), the root is
   formatted ext4 with its journal, and `/init` runs `e2fsck -p` before mounting it read-write.
   No ext2 interim.
3. **The self-hosting tree is installed by default**, together with **git**, built with tcc, so
   the installed system can fetch, pull and push the project repository and the pinned upstream
   sources.  It can be left out with an option, not the other way round.
4. **The host's `install.sh` gets `--mode disk`**: the same layout, file systems, system and boot
   loader written from a Linux host onto a drive or an image file.
5. **On UEFI the kernel boots without a boot loader** (2026-11-30): the kernel has the EFI stub
   (`CONFIG_EFI_STUB`, kernels/linux/drivers.config), the firmware starts the bzImage on the ESP
   itself, and a firmware boot entry's load options are its command line (`root=PARTUUID=... ro
   rootwait init=/init console=...`; an `initrd=\...` there would load an initramfs). GRUB stays
   for BIOS. Still to settle for the installer: the boot entries need a tool to write them
   (efibootmgr with its efivar library, built with tcc, or a small one of our own over
   efivarfs), one entry per menu choice (graphical login, text console, ...) instead of a
   grub.cfg menu, and the removable-media path `\EFI\BOOT\BOOTX64.EFI` has no load options, so
   a kernel there would need its command line built in (CONFIG_CMDLINE), which cannot know the
   root's PARTUUID; that path may keep a small fallback (GRUB, or a built-in `root=LABEL=`-like
   rule). Measured so far: the x86_64 kernel built by tcc with the stub boots from OVMF as
   `\EFI\BOOT\BOOTX64.EFI` (built-in command line for the test) through its initramfs to the
   Autarkeia banner. KASLR is on for x86_64: the moved kernel faulted early until tld's
   `--emit-relocs` wrote the relocation of a relaxed GOT load (`mov $sym`: R_X86_64_32S, as GNU
   ld) instead of the GOTPCRELX the kernel's relocs tool skips (41 087 absolute references were
   missing from vmlinux.relocs); it boots through GRUB and passes devices-test. Not yet: the i386
   kernel on 32-bit UEFI (no ia32 OVMF on the host), and KASLR on i386 (off in i386.config: the
   moved kernel starts without the boot loader's boot_params; the loss is in the decompressor).

## What exists today, and what it means for the design

| Fact (as of 2026-11-27) | Consequence |
|---|---|
| The whole system runs from RAM: GRUB loads `initramfs.cpio.gz` (51 MB x86_64, 48 MB i386), `rootfstype=ramfs`, `/init` is `userland/busybox-init.c` run by `tcc -run` | an installed system is that same tree unpacked onto a disk partition; nothing on it needs a different build |
| Guest scripts must be C run with `tcc -run` (memory: guest scripts in C) | the installer is `userland/installer.c` and the sync tool `userland/selfhost/autarkeia-sync.c`, C scripts, not shell scripts |
| busybox has `fdisk` (MBR only, no `FDISK_SUPPORT_LARGE_DISKS`, GPT read off), `mke2fs` (ext2 only), `mkfs.vfat`, `mkswap`/`swapon`, `blkid`, `cpio`, `xz`, `switch_root`, `chpasswd`; no `e2fsck`, no `sfdisk`, no GPT writer | the installer writes the GPT itself (in C); ext4 needs e2fsprogs built with tcc (decision 2) |
| Kernel: `EFI_PARTITION`, `EXT4_FS`, `VFAT_FS`, `NLS_CODEPAGE_437`, `NLS_ISO8859_1`, `EFIVAR_FS`, NVMe, AHCI, ATA_PIIX, USB storage, SDHCI, all built in; `EFI_STUB` since 2026-11-30 (decision 5; KASLR off) | the kernel mounts a GPT ext4 root with no initramfs (`root=PARTUUID=...`); on UEFI the firmware starts it directly, on BIOS GRUB loads it |
| GRUB is not built by tcc; the host's `grub-mkrescue` makes the ISO (`boot/mkiso.sh`); the host has `/usr/lib/grub/{i386-pc,x86_64-efi,i386-efi}` | the GRUB pieces a disk needs are made on the host at ISO build time and shipped on the ISO; the guest only copies and patches them |
| Firmware lives xz-compressed in the ISO's `/firmware`, found by `userland/firmware-medium.c` through `tcc.firmware=ID` and `/firmware/.id` | the installer finds its payload the same way and copies `/firmware` to `/lib/firmware` on the disk (the loader takes `NAME.xz`) |
| zlib, LibreSSL, curl and expat are already built with tcc (for links/NetSurf/fontconfig); git's own Makefile needs no autotools | git needs no new libraries (stage 1) |
| `out/<arch>/initramfs-selfhost.cpio` (step `selfhost`) holds the pruned sources and the toolchain; `userland/selfhost/build-disk.c` formats only a disk marked with a magic string | the installed self-hosting tree comes from that image; the automatic install test uses the same marked-disk idea |

## Disk layout

GPT on every disk (works past 2 TiB, and UEFI firmware expects it), with a protective MBR that
carries GRUB's BIOS boot sector, so one disk boots on both firmwares:

| # | Size | Type GUID | File system | Content |
|---|---|---|---|---|
| 1 | 1 MiB at LBA 2048 | BIOS boot `21686148-6449-6E6F-744E-656564454649` | none | GRUB's i386-pc `core.img` |
| 2 | 256 MiB | EFI System `C12A7328-F81F-11D2-BA4B-00A0C93EC93B` | FAT32, label `AUTARKEIA` | `EFI/BOOT/BOOTX64.EFI`, `EFI/BOOT/BOOTIA32.EFI`, `boot/grub/grub.cfg`, `boot/bzImage`, `boot/grub/<platform>/` modules |
| 3 | optional, default min(RAM, 2 GiB) | Linux swap `0657FD6D-A4AB-43C4-84E5-0933C84B4F4F` | swap | — |
| 4 | the rest, at least 8 GiB | Linux root x86-64 `4F68BCE3-E8CD-4DB1-96E7-FBCAF984B709` / x86 `44479540-F297-41B2-9AF7-D131D5F0458A` | ext4, label `autarkeia` | the system, the self-hosting tree, `/home` |

The minimum disk is 10 GiB: the self-hosting kernel build alone takes 1.3 GB (i386) to 1.7 GB
(x86_64) of source and objects, and git checkouts of the components need room on top.

The kernel and GRUB's config sit on the FAT partition, so GRUB needs only `part_gpt` and `fat`
and the kernel can be replaced from any OS.  The root partition's PARTUUID is random per install
and is written into `grub.cfg` as `root=PARTUUID=<uuid>`; the disk's own name (`sda`, `nvme0n1`)
is never used, since it changes between machines and boot orders.

Whole-disk install only in stages 1-5; installing next to another OS is stage 6.

## Boot chain of the installed system

1. BIOS: the MBR boot code (GRUB `boot.img`, its core-image LBA patched to 2048) loads `core.img`
   from partition 1.  UEFI: the firmware starts `EFI/BOOT/BOOTX64.EFI` (or `BOOTIA32.EFI` on 32-bit
   UEFI) from the ESP's removable-media path; no NVRAM entry is needed (stage 5 adds one).
2. Both GRUB images carry an embedded early config made on the host:
   `search --no-floppy --file --set=root /autarkeia/installed` then
   `set prefix=($root)/boot/grub` and `configfile`.  The marker file is written by the installer.
   (A second installed disk in the same machine would be ambiguous; GRUB picks the first one it
   finds.  Accepted; documented in the installer's help.)
3. `grub.cfg` (written by the installer; entries: graphical login, graphical mode without a
   login, text console, serial first):
   `linux /boot/bzImage root=PARTUUID=<uuid> rootfstype=ext4 ro rootwait init=/init console=... tcc.xdm`
   with no `initrd` line: the kernel mounts the disk itself, read-only, and boot skips GRUB's slow
   51 MB initrd read (7 s of the ISO boot's black screen were initrd reading).
4. `/init` on the disk is the same `busybox-init.c`; it checks the root with `e2fsck -p` and
   remounts it read-write (stage 3).

## The GRUB pieces, made on the host (`boot/install-grub.sh`, from `boot/mkiso.sh`)

A directory `/install/grub/` on the ISO, made from the host's GRUB by `boot/install-grub.sh`
(done 2026-12-02; `install.sh --mode disk` and the stage-1 test use the same script):

- `mbr.bin` — the first 440 bytes of `/usr/lib/grub/i386-pc/boot.img`, with the three fields
  grub-bios-setup patches set by the script itself: the core image's LBA (offset 0x5c) = 2048,
  the boot drive (0x64) = 0xff (the one the BIOS passes), and the drive check's jump (0x66)
  replaced by two NOPs (the workaround for BIOSes that pass 0x00/0x01 for a hard disk).  The
  writer puts it into MBR bytes 0-439 and keeps the disk's own bytes 440-511 (disk signature
  and the protective partition table).
- `core.img` — `grub-mkimage -O i386-pc -c early.cfg -p /boot/grub biosdisk part_gpt part_msdos
  fat search search_fs_file configfile normal echo` (223 sectors with GRUB 2.14), its first
  sector's block list (diskboot's, the last 12 bytes: start, length, segment) moved from LBA 2
  to 2049, since partition 1 is always at LBA 2048.  **No grub-bios-setup or grub-install**:
  both resolve the host's own disks (grub-bios-setup reached for the host's root partition in
  the GRUB-by-tcc trial).  The script checks the two LBAs and that the image fits the 1 MiB
  partition; the installer checks them again before writing.
- `BOOTX64.EFI`, `BOOTIA32.EFI` — the same modules for `x86_64-efi` and `i386-efi` (the latter
  when the host has grub-efi-ia32-bin), for the ESP's `EFI/BOOT/`.
- `early.cfg` — embedded in all three: `search --no-floppy --file --set=root
  /autarkeia/installed`, `set prefix=($root)/boot/grub`; normal then reads
  `$prefix/grub.cfg` from the ESP.
- `modules/<platform>/` — every `.mod` and `.lst` of the three platforms (11 MB in all), for the
  ESP's `boot/grub/<platform>/`: normal loads `linux`, `serial`, `all_video`, ... from there.
- `SHA256SUMS` over all of them.

`/install/repo.bundle` is the project repository (`git bundle` of HEAD, every branch and tag,
3.5 MB), the installed system's `/usr/src/autarkeia`.

Still the host's GRUB, as for the ISO: the tcc-built GRUB (patches/grub, below) can replace it
once GRUB is a pinned component with a build step; the pieces have the same form.

## New packages built with tcc (stage 1)

Status 2026-12-01: **e2fsprogs is done** (step `e2fsprogs`, in `all` and the parallel graph):
1.47.4 builds with tcc on x86_64 and i386 with no tcc fix; two e2fsprogs bugs with compilers that
are not GCC are patches/e2fsprogs/upstreamable/0001-0002 (without 0002, i386 file offsets were
32 bits and mke2fs failed on file systems of 2 GiB or more: 6 tests).  `make check` passes on
both arches (19 unit tests, 389 regression tests, none failed).  The images carry mke2fs,
e2fsck, tune2fs (+ the mkfs.ext* / fsck.ext* links) and /etc/mke2fs.conf in /usr/sbin, ahead of
busybox's ext2-only mke2fs; in the guest (x86_64 and i386) mkfs.ext4 on an IDE disk, mount as
ext4, a 4 MB file written, e2fsck -fn clean, tune2fs -L, the file read back intact, and the
host's e2fsck accepts the result.

**git and tig are done** (steps `git` and `tig`, 2026-12-01): git 2.56.1 and tig 2.6.1 build with
tcc unpatched on both arches; git's `make all` (its fuzz programs) needed tcc fix 177,
`-Wl,--allow-multiple-definition`.  git: no Rust (on by default since 2.52), Perl, Python, Tcl/Tk,
gettext; its own regex (`NO_REGEX=NeedsStartEnd`, musl lacks REG_STARTEND); `ICONV_OMITS_BOM`
(musl's iconv writes UTF-16/32 without a BOM); the dumb-HTTP, WebDAV, daemon, http-backend,
git-shell, imap-send and scalar programs are left out (7-8 MB each: tcc's .text is about twice
gcc's).  The test suite passes on x86_64 and on i386: 1059 scripts, the only failures were the
three encoding scripts (t0028, t2082, t3434), whose expected files come from the host's glibc
`iconv`; with an `iconv` command built on musl on PATH (tests/git/iconv.c, a 30-line wrapper of
musl's iconv(3), built by musl-tcc) they pass too.  tig: `make test` 568 assertions in 150 tests with
that git.  Both are in the self-hosting image only (19 MB x86_64, 14 MB i386 staged), not in the
live image; in the guest (x86_64 and i386, 1.5 GB) a `git clone` over HTTPS from GitHub
(certificates checked against /etc/ssl/cert.pem), `git fsck`, a commit, and tig's main view
(TIG_SCRIPT `:save-display`) work.  **The boot pieces are done** (2026-12-02): `boot/install-grub.sh` above, `/install/grub` and
`/install/repo.bundle` on the ISO, and `tests/installer/stage1-boot.sh [--arch A] [--firmware
bios|efi]`, which writes them by hand with the planned layout onto a sparse 1.3 GB image (GPT
by the host's sfdisk; the ESP with mtools; partition 3 an ext4 root, the busybox image unpacked
by the host's `mkfs.ext4 -d`) and boots it: grub.cfg from the ESP, `root=PARTUUID=... ro
rootwait` with no initrd, the root mounted by the kernel (sda3, ext4, read-only), the banner.
It passes on x86_64 and i386, on SeaBIOS and on OVMF (i386 on the 64-bit OVMF, BOOTX64.EFI
loading the 32-bit kernel: the host has no ovmf-ia32).  Stage 1 is complete; stage 2
(`install.sh --mode disk`) is next.

- **e2fsprogs** (pinned release tarball in `sources.lock`, `patches/e2fsprogs/`): `mke2fs`
  (`mkfs.ext4`), `e2fsck` (`fsck.ext4`), `tune2fs`, `blkid` is busybox's.  Static, musl, its
  shipped `configure` run as the other components' are (the host has no autotools; the
  configure script itself needs none).  In the busybox image (the installer needs them on the
  live system) and on the disk.
- **git** (pinned release tarball, `patches/git/`): built with its own Makefile and
  `NO_PERL NO_PYTHON NO_TCLTK NO_GETTEXT NO_INSTALL_HARDLINKS`, `CURLDIR`/`OPENSSLDIR` pointing at
  the tcc-built curl and LibreSSL (smart HTTPS transport: `git-remote-https`), zlib, expat
  (`http-push`).  The few git commands that are still shell scripts run under busybox `sh`;
  that is git's own internals, not a guest script of ours.  The CA bundle curl already uses is
  git's `http.sslCAInfo`.  On the disk, and in the self-hosting image (so the live self-hosting
  boot has it too).
- Both are new tcc targets: every tcc bug they turn up is fixed in `src/tinycc`, exported, and
  recorded in FIX-LOG.md and the tcc fix log memory; their test suites (`make check` of e2fsprogs,
  a subset of git's `t/` that runs without Perl) go into the regression notes.

## The installer: `userland/installer.c` (`/usr/sbin/autarkeia-install`)

A C script in the busybox image (added to `userland/initramfs.list`), run as root on a console.
Steps, each printed as it runs:

1. **Find the payload.** Reuse firmware-medium's search (factor the medium search out of
   `firmware-medium.c` into a shared header, or call `firmware-medium --mount-only`): the mounted
   boot medium at `/run/boot-medium` with `boot/bzImage`, `boot/initramfs.cpio.gz`,
   `boot/initramfs-selfhost.cpio`, `/firmware`, `/install/grub/` and `/install/repo.bundle`.
   Extend the search to FAT (the `install.sh --mode files` stick) as well as iso9660.  No medium
   (a direct `run.sh` boot): stop with a clear message.
2. **Choose the disk.** List `/sys/block/*` that are disks (not `loop`, `ram`, `sr`, `zram`), with
   size, model (`device/model`), removable flag and existing partitions/labels (`blkid`).  Refuse
   the disk the medium is on, any disk with a mounted partition, and disks under 10 GiB (under
   4 GiB with `--no-selfhost`).
3. **Confirm.** Show the disk, its size and what is on it, then require typing the disk's name
   (`sda`) — not just "y".  `--yes` skips this only together with `--disk`, and the automatic mode
   (below) only accepts a disk marked `TCC-INSTALL-DISK` in its first bytes.
4. **Accounts (mandatory, decision 1).** A new root password (asked twice, at least 8
   characters, not one of the image's published passwords), the user's login name (checked
   against existing system names) and password.  Stored only as hashes (musl `crypt()` with
   SHA-512, `$6$`); no plain text is written anywhere.
5. **Options** (defaults in brackets): swap partition [min(RAM, 2 GiB), 0 = none]; host name
   [autarkeia]; the default boot entry [graphical login]; copy the firmware [yes, ~120 MB];
   the self-hosting tree and git [yes; `--no-selfhost` leaves them out].
6. **Partition.** Write GPT (primary header at LBA 1, entries at LBA 2-33, backup at the end,
   CRC32 over both) and the protective MBR, in C — ~200 lines, no new tool.  Random disk GUID and
   PARTUUIDs from `/dev/urandom`.  `BLKRRPART` ioctl, then wait for the partition nodes
   (`nvme0n1p4` vs `sda4` naming).
7. **Format.** `mkfs.vfat -F 32 -n AUTARKEIA`, `mkswap`, `mkfs.ext4 -L autarkeia` (e2fsprogs).
8. **Copy the system.** Mount root on `/mnt/target`; `gzip -dc boot/initramfs.cpio.gz | cpio -idm`
   from the medium (the pristine image, not the running RAM tree, which holds runtime state); the
   medium's `/firmware` → `/lib/firmware` (`cp -a`, xz files as they are); the self-hosting cpio on
   top (toolchain and sources); git and e2fsprogs if the base image lacks them.
9. **The self-hosting tree as git repositories.** `/usr/src/autarkeia` is a clone of
   `/install/repo.bundle` (the project repository with its history, made by mkiso.sh with
   `git bundle create --all`), with `origin` set to https://github.com/endotermic/tinycc-os-kernel
   and the checkout at the commit the ISO was built from.  The pruned component sources of the
   self-hosting image become `/usr/src/autarkeia/src/<component>`, each committed as a local git
   repository on branch `patched` with its pinned upstream URL from `sources.lock` as `upstream`,
   so `autarkeia-sync` (stage 4) can fetch the full history later.
10. **System files.** `/etc/fstab` (root by PARTUUID with `errors=remount-ro`, ESP on `/boot/efi`,
    swap), `/etc/hostname`, `/etc/autarkeia-installed` (date, version from `/etc/os-release`, disk
    GUID, the project commit); `/etc/passwd`, `/etc/shadow`, `/etc/group` rewritten: root with the
    new hash, the user's account (home `/home/<name>`, groups for audio, video, input), the demo
    accounts removed; the xdm greeter text (which lists the live image's accounts and passwords)
    replaced by a plain login prompt.
11. **Boot loader.** Mount the ESP; copy `bzImage` to `boot/`, the EFI images to `EFI/BOOT/`, the
    modules to `boot/grub/<platform>/`, write `boot/grub/grub.cfg` and `/autarkeia/installed`; write
    MBR bytes 0-439 and partition 1 from `/install/grub/` (checksums checked first).
12. **Verify and finish.** `sync`; read back and compare the kernel, `grub.cfg` and the GRUB
    blobs; `e2fsck -n` the root after unmounting; print "remove the medium and reboot"; offer to
    reboot.

Entry points:

- a new ISO menu entry "Install Autarkeia OS to a hard disk": `tcc.install` on the command line
  makes `/init` run the installer on the screen console after the banner (text mode, no X), and
  a root shell after it;
- `autarkeia-install` from any root shell, and a JWM menu entry that opens it in mlterm (stage 5);
- automatic: `tcc.install=auto` (and `run.sh --install`, via the SMBIOS OEM string like
  `menu=selfhost`) installs on the one marked disk, then powers off — for tests.  The marked
  disk's first sector holds `TCC-INSTALL-DISK` and a small key=value block (root hash, user name,
  user hash, options) written by the test script; the installer reads it before wiping the disk.

Options: `--disk NAME`, `--yes`, `--swap SIZE`, `--hostname NAME`, `--user NAME`,
`--no-selfhost`, `--no-firmware`, `--auto`, `--list`, `-h`.  Passwords are only ever asked on
the terminal or read as hashes from the marked disk; there is no password option.

Status 2026-12-02: **the installer works in its automatic mode** (`userland/installer.c`,
`/usr/sbin/autarkeia-install` in the busybox image).  It finds the payload on
`/run/boot-medium` (or mounts each CD and disk as iso9660 or vfat), checks the GRUB pieces'
SHA256SUMS, lists the disks of `/sys/block` (refusing the medium's, one with a mounted
partition, one too small; first it pauses the desktop's automounter, `autarkeia-drives`, by
writing its own PID to `/run/autarkeia-drives.pause`: the automounter unmounts the drives it
mounted, mounts nothing while that process lives, and answers with that PID in
`/run/autarkeia-drives.paused`, which the installer waits for; /init does not start the
automounter on a tcc.install boot at all, 2026-12-05), writes GPT itself (protective MBR, both headers and tables, CRC32;
`sfdisk --verify` and `sgdisk -v` find no problems), re-reads the partitions (BLKRRPART, the
nodes found through `/sys/block/<disk>/<part>/partition`, so `sda4` and `nvme0n1p4` alike),
formats with busybox's mkfs.vfat and mkswap and e2fsprogs' mke2fs, unpacks the images with
cpio as root, clones the bundle with the new system's git in a chroot (with `/dev` and `/proc`
mounted there), fills the same templates as boot/write-disk.sh (on the ISO as
`/install/templates`), writes the ESP, the MBR boot code and core.img, and verifies.  The ISO
has the entry "Install Autarkeia OS to a hard disk" (`--id install`; `tcc.install`: /init runs
the installer on the console, then the live shell; `tcc.install=auto`: the marked disk, then
power off; the SMBIOS OEM string `menu=install ARGS` selects it).
`tests/installer/disk-image.sh --writer guest` installs from the ISO in QEMU onto a marked blank
12 GiB disk (the test accounts' hashes and the options in the marker sector) and then runs the
same 36 checks as for install.sh's image: all pass on x86_64 and i386; devices-test still passes.
`tests/installer/run.sh [--arch ARCH] [--only interactive|refusals]` covers the rest:
the interactive mode answered on the serial console (the disk, its name to confirm, a login
name, both passwords twice, a host name; no password echoed; the hashes in /etc/shadow are of
the typed passwords, the host name is set), the installed disk booted alone with GRUB's default
entry (the graphical login: the serial port gets its own getty when it is a console but not the
primary one), a login there, `su` with the root password, and `autarkeia-sync --no-pull tinycc`
over the network; and four refusals of the automatic mode, each with its message and the disk
left untouched (an unmarked disk, a marked disk under 10 GiB, a marker without `user_hash`, a
marker with the hash of a published password: both writers check a hash against the published
passwords and the empty one with its own salt).  `./run.sh --install` boots the ISO's installer
entry with `out/<arch>/install/disk.img` (16 GiB, sparse) attached, the installer on the serial
console.  An install onto `run.sh`'s permanent test disk (`disks/testdisk.img`, from the live
system's desktop shortcut or menu) is booted by `./run.sh --disk`, also the last entry of
`./run.sh`'s menu when the disk holds one: the disk is the boot disk then (its GRUB, the
graphical login; 2026-12-07).

The self-hosting tree is the working copy the ISO was built from: `boot/mkiso.sh` adds, when
the tree has changes not committed, `refs/autarkeia/working` to `install/repo.bundle` (a
commit of the working tree on top of HEAD, made with a temporary index); both writers check out
HEAD and restore that commit's files over it (`git restore --worktree`), so the installed tree
has the same uncommitted changes, and `/etc/autarkeia-installed` names it (`working=`;
`tests/installer/disk-image.sh` compares the changed files).  An ISO built without
`--selfhost` has no self-hosting image, and its installs no tree (2026-12-07): the guest
installer says so and goes on without it in every mode (2026-12-11; before, `--auto` and `--yes`
stopped there, and a marker's `selfhost=0` came too late to help); only a marker that asks for
the tree (`selfhost=1`) is refused on such a medium.  The release ISOs are built that way.

Step 9 is done differently from the plan above: the self-hosting image's pruned sources stay
in `/usr/src` (build-kernel's, so self-hosting works offline), and the components become real
repositories through **`autarkeia-sync`** (`userland/selfhost/autarkeia-sync.c`, in the
self-hosting image and so on the installed disk): `git pull --ff-only` in `/usr/src/autarkeia`,
then for each component named (default tinycc and make; `--all` everything of sources.lock)
`src/<component>` at its pin, a git component fetched shallowly as branch `base` (each URL of
sources.lock in turn, the one that answered kept as remote `upstream`), a release tarball
downloaded with curl, checked against its sha256 and committed as `base`; then the patch
series with `git am` on branch `patched`.  A component at the same pin and series is left
alone; extra local commits on `patched` stop it (export them first).  Checked on the host:
tinycc's `patched` gets the same tree as the host's own src/tinycc (809042db), make's base
the release; in the installed guest the test above.

Status 2026-12-02, **stage 5 (comfort): done.**

- **The UEFI boot entry.**  Booted on UEFI, the installer writes `Boot####` "Autarkeia OS"
  through efivarfs (mounted on `/sys/firmware/efi/efivars` when needed): an EFI_LOAD_OPTION
  with the ESP's hard-drive device path (partition 2, GPT, its PARTUUID, start and size) and
  the file path of the removable image the firmware's word size calls for
  (`/sys/firmware/efi/fw_platform_size`: `\EFI\BOOT\BOOTX64.EFI` or `BOOTIA32.EFI`), then
  `BootOrder` with it first and the firmware's other entries after it (efivarfs' immutable flag
  cleared first).  An entry of ours for the same partition is reused; `--no-nvram` skips it;
  on BIOS it says there is nothing to do.  OVMF boots through it ("BdsDxe: starting Boot0005
  "Autarkeia OS" from HD(2,GPT,...)/\EFI\BOOT\BOOTX64.EFI").
- **`autarkeia-install --upgrade`** (from the live medium; `tcc.install=upgrade` runs it
  unattended on the one installed disk and powers off): the installed disk is the one with an
  "EFI System" partition holding `/autarkeia/installed` and an "autarkeia" partition (found by
  the GPT names in `/sys/block/*/*/uevent`'s PARTNAME); `e2fsck -p`, then the system image, the
  self-hosting image and the firmware unpacked over the root while `/etc/passwd`, `shadow`,
  `group`, `hostname`, `fstab` and `autarkeia-installed` are saved and put back (`/home`,
  `/root` and `/usr/src/autarkeia` are not in the images and stay; the demo homes the images
  carry are removed again), `upgraded=DATE version=...` appended to the record, the new kernel
  on the ESP with the old one as `boot/bzImage.prev`, the EFI images and modules, grub.cfg from
  the new templates with the same PARTUUIDs and default entry, the MBR boot code and core.img,
  the UEFI entry again; verified.
- **`autarkeia-install --kernel FILE`** on the running installed system (a kernel build-kernel
  made): checked to be a bzImage ("HdrS"), the running kernel kept as `bzImage.prev`, the new
  one in place.  grub.cfg's last entry boots `bzImage.prev`.
- **The JWM menu** has "Install Autarkeia OS to a hard disk": mlterm running the installer as
  root (`su`, no password on the live system) and waiting for Enter at the end.  The live desktop has the same as an icon (2026-12-05): "Install Autarkeia OS", with the
  system's logo on a transparent background.  /init copies `userland/install-shortcut.c`
  (in the image as `/usr/share/autarkeia/install-shortcut`) into each live account's
  `~/Desktop` at boot (gen_init_cpio's lists cannot carry a name with spaces; an installed
  system never gets it, as the installer copies the image's desktop skeleton, which lacks it);
  xfiles shows it with its built-in icon "autarkeia" (patches/xfiles/features/0007, a 64x64 XPM
  made by `docs/logo/icon.py`, which draws the logo's viper solid from logo.py's geometry --
  a shaded body, belly scales, blotches, the head with its eye, a dark outline -- with "tcc"
  drawn at icon size in the ring, 251 colours, on a transparent background; the fileIcons
  resource maps `Install*Autarkeia*` to it), xfilesthumb leaves
  executable `#!` scripts their icon instead of drawing a text page, and a double click runs it
  through xdg-open in a terminal window.  Checked on the i386 desktop (QMP screendumps): the
  icon on the wallpaper, the double click, the installer as root.  On an
  installed system the installer refuses a fresh install and names the upgrade and `--kernel`.

`tests/installer/run.sh --only comfort`: an automatic install on OVMF with a persistent NVRAM
file (the entry written, first in BootOrder), the disk booted alone through that entry, a
login, a file written, `--kernel`, then the ISO's upgrade on SeaBIOS: `/etc/shadow` byte for
byte the same, the file kept, the upgrade recorded, no demo account back, a login afterwards.
All pass on x86_64.  (OVMF on this host hangs at power-on about one run in three or four, with
any CPU count or serial backend; the test starts such a run again when no "BdsDxe" line comes
within 45 s.)

Status 2026-12-02, **stage 6 (next to another system): built and tested in QEMU** — before
stages 1-5 were used on real hardware, which the plan below asks for first; treat it as
untried on real machines.  `autarkeia-install --alongside [--partition N]`:

- **UEFI only**, with the firmware's runtime services: the other system's boot code (the MBR,
  core.img's gap, `EFI/BOOT`) is never touched, so our system starts through its own firmware
  boot entry.  Booted by BIOS, or as an i386 kernel on 64-bit UEFI (no runtime services, no
  efivarfs), it refuses before writing anything.
- **The disk's own GPT** is read and checked (signature, header and table CRC32) and kept: the
  new root (and `--swap`) partition goes into the largest free MiB-aligned stretch, or
  `--partition N` is reformatted as the root; the new entries go into empty slots and both
  copies of the table are written again with new CRCs (`sfdisk --verify` clean).  The kernel
  re-reads the table, or, when another partition of the disk is in use, gets the new ones with
  BLKPG_ADD_PARTITION.
- **The ESP is shared**: found by its type GUID (its name is the other system's), at least 48 MiB
  free; ours is all under `EFI/autarkeia`: `grubx64.efi` / `grubia32.efi` (made by
  boot/install-grub.sh with an embedded config that searches for `/EFI/autarkeia/installed` and
  reads `EFI/autarkeia/grub/grub.cfg`), the modules in `EFI/autarkeia/grub`, the kernel as
  `EFI/autarkeia/bzImage` (the templates' `@KERNEL@`).  Then `Boot####` "Autarkeia OS" for
  `\EFI\autarkeia\grubx64.efi`, first in BootOrder, the other system's entries after it.
- `/etc/autarkeia-installed` records `layout=alongside`; `--upgrade` and `--kernel` read it and
  keep to `EFI/autarkeia` (no `EFI/BOOT`, no MBR code, no core.img), and find the shared ESP by
  its type.
- The automatic mode takes a disk with another system when its ESP holds `TCC-INSTALL-HERE`
  (the marker's lines; removed after the install), so a test never needs the disk's first sector.

`tests/installer/run.sh --only alongside` makes such a disk (an ESP named "EFI system
partition" with the other system's `EFI/BOOT/BOOTX64.EFI` and `EFI/otheros/loader.efi`, a 2 GiB
ext4 partition of its data, free space) and checks on OVMF: the install next to it; the other
partition and the MBR's boot code byte for byte the same; the other system's ESP files the
same; ours in `EFI/autarkeia`; the marker gone; the GPT valid with three partitions; the boot
through our entry and a login; then the ISO's upgrade (on SeaBIOS: on OVMF our entry, first in
BootOrder, starts the installed system rather than the CD, as a real machine would without its
boot menu), the other system's files still the same, and a login.  Not covered: shrinking
another system's partition to make room (its own tools do that), and a BIOS machine.

## The host side: `install.sh --mode disk`

A third mode next to `raw` and `files`, for a drive attached to the host (USB-SATA adapter,
external SSD, an SD card for a small machine) or, with `--image FILE --size SIZE`, a disk image
for a virtual machine:

- the same GPT layout (host `sfdisk`), `mkfs.vfat`, `mkswap`, `mkfs.ext4` (host e2fsprogs,
  checked with `need_tool mkfs.ext4:e2fsprogs`), the same payload taken from the chosen ISO
  (`xorriso -osirrox` extracts `boot/`, `/firmware`, `/install/`), the same repo bundle and
  component repositories (host `git`), the same boot blobs written with `dd`;
- the same mandatory accounts: it asks for the root password and the user's account, hashes
  them with `openssl passwd -6` (or `mkpasswd`), and writes the same `/etc/passwd`, `/etc/shadow`,
  `/etc/group`, `/etc/fstab`, `grub.cfg` as the guest installer — the file contents come from
  one description (a shared template file under `boot/install/`, read by both `installer.c` and
  install.sh), so the two cannot drift;
- the existing safety rules apply: the menu offers only removable/USB drives, a disk holding a
  mounted system file system is refused, `--device` must name a whole drive, final confirmation
  unless `--yes`; `INSTALL_ALLOW_LOOP=1` for loop devices;
- `--verify` reads back the boot files like `files` mode, and runs `e2fsck -fn` on the root.

Status 2026-12-02: **done for disk images, not yet run on a drive.**  `install.sh --mode disk`
asks for the ISO, the drive (or takes `--image FILE --size SIZE`), the user's login name and the
two passwords (each twice, without echo, at least 8 characters, none of the published ones;
hashed with `openssl passwd -6`), or takes `--accounts FILE` with the hashes; then
`boot/write-disk.sh` writes:

- the GPT layout above with the host's sfdisk (the root is partition 3, or 4 after a swap
  partition; its type GUID is the image's architecture, read from its busybox's ELF class);
- `mbr.bin` and `core.img` from the ISO's `/install/grub` (checked against its SHA256SUMS);
- the ESP as a FAT32 image file filled with mtools (the EFI images, the modules, `bzImage`,
  `grub.cfg` from `boot/install/grub.cfg.in`, `/autarkeia/installed`), written with dd;
- the root as an ext4 image file made **under fakeroot**: the system image unpacked with
  `cpio -idm`, the self-hosting image on top, the ISO's `/firmware` as `/lib/firmware`, the demo
  accounts' homes replaced by the user's (from their desktop skeleton, owned by uid 1000),
  `/etc/passwd`, `group`, `shadow`, `fstab`, `hostname`, `autarkeia-installed` from the templates in
  `boot/install/` (shared with the guest installer), `/usr/src/autarkeia` cloned from the ISO's
  `repo.bundle` with `origin` set to GitHub; then `mkfs.ext4 -d` in the same fakeroot session, so
  the file system has the images' owners, modes, setuid bits and device nodes and no root is
  needed.  On an image it is the partition's size (sparse); on a drive it is compact, written
  whole and grown with `resize2fs` (a sparse write would leave the drive's old bytes where the
  new file system expects zeroes);
- then everything is read back and compared (MBR code, core.img, the kernel, grub.cfg and
  BOOTX64.EFI on the ESP, the root image), and the root checked with `e2fsck -fn`.

A 12 GiB image with the self-hosting tree and the firmware takes 25 s.
`tests/installer/disk-image.sh [--arch ARCH]` writes one through install.sh with random test
passwords and checks it from the host with debugfs (owners and modes of `/`, `/etc/shadow`, the
user's home, the setuid X server and busybox; the new root hash, no demo accounts, no empty root
password, fstab, the git repository, git, tig, e2fsprogs, the firmware), then boots it on SeaBIOS
and OVMF: all 21 checks pass on x86_64 and i386 (i386 on the 64-bit OVMF).  The interactive
questions were checked through a pty (refusals, and hashes that match the typed passwords).
Not run yet: `--device` (needs sudo and a spare drive or `INSTALL_ALLOW_LOOP=1` with a loop
device).

What the boots showed for stage 3 (fixed there): the root was read-only when `/init` made
busybox's applet links, the console shell was a `login -f ada` (no such account any more), so
the machine rebooted after the banner, and the banner and the xdm greeter listed the demo
accounts.

## Changes to `/init` (`userland/busybox-init.c`) for a disk root

- Detect the root: `statfs("/")` gives `RAMFS_MAGIC` (live) or `EXT4_SUPER_MAGIC` (installed).
- Installed: `e2fsck -p` on the root device (still read-only); exit code 1 → go on, 2 → reboot,
  4 or more → a root shell on the console with the message to run `e2fsck` by hand.  Then remount
  `/` rw, mount tmpfs on `/tmp` and `/run`, `swapon -a`, `mount -a` (the ESP on `/boot/efi`), set
  the host name; skip `busybox --install -s` when the links already exist (they persist now),
  and skip `firmware-medium` (the files are in `/lib/firmware`).
- On shutdown/reboot: `sync`, `swapoff -a`, unmount `/boot/efi`, remount `/` read-only before
  `reboot(2)`.
- The banner says "installed on <disk> (PARTUUID ...)" instead of "running from RAM".
- Anything that writes into `/etc` at boot must not grow files on every boot (check
  `udhcpc-script.c`, resolv.conf, the xdm and startx scripts).

Status 2026-12-02: **done** (`userland/busybox-init.c`).  `/init` tells the two apart by
`statfs("/")` (ext4's magic).  Installed: the root's device from `stat("/")` and sysfs
(`/sys/dev/block/MAJ:MIN/uevent`: DEVNAME, PARTUUID), `e2fsck -p` on it while it is read-only
(exit 1: on; 2: reboot; 4 or more, or no e2fsck: a shell on the console with the message),
the remount read-write, tmpfs on `/tmp` and `/run`, the host name, then `/etc/fstab` read by
`/init` itself (a `PARTUUID=` is found in `/sys/class/block/*/uevent`; swap with swapon(2), the
rest with busybox mount); `busybox --install -s` only when the links are missing (first boot),
no firmware-medium.  The consoles ask for a login: a getty on tty1 as well (after the banner),
and on the console a `login` prompt again after every session; tcc.startx runs as the user of
UID 1000.  At poweroff, reboot or halt, after the other processes: swapoff, the other file
systems unmounted, the root remounted read-only ("root file system remounted read-only").
The banner says "installed on /dev/sda4 (PARTUUID ..., ext4), <date>" and names root and the
user instead of the demo accounts; Xsetup_0 starts no help window when
`/etc/autarkeia-installed` exists.  Nothing at boot appends to files (udhcpc's resolv.conf is
rewritten, xdm's pid file too).  `tests/installer/disk-image.sh` checks it on x86_64 and i386
(36 checks: login, rw root, file kept across boots and firmwares, clean shutdown, QEMU killed
in a 200 MB write: the kernel replays the journal, e2fsck -p finds the root clean, the system
comes up); devices-test (18/18) and the stage-1 test still pass with the live image's /init.

## Stages

1. **Packages and boot pieces** — e2fsprogs and git built with tcc on both arches (new steps in
   `scripts/build.sh`, in `all`); mkiso.sh makes `/install/grub/` for i386-pc, x86_64-efi and
   i386-efi and `/install/repo.bundle`.  A host-only test writes the boot pieces onto a sparse
   image together with a hand-made ext4 root (host `sfdisk`, `mkfs`) and boots it in QEMU on
   SeaBIOS and OVMF to the banner.  This proves the boot chain before any guest code exists.
2. **`install.sh --mode disk`** — the host writer, built on the stage-1 test code and the shared
   templates; its `--image` output is the first real installed system and the test bed for
   stage 3.
3. **`/init` on a disk root** — the busybox-init.c changes above, including `e2fsck -p` and the
   read-only remount at shutdown; tested on the stage-2 image (also after killing QEMU mid-write:
   the next boot must replay the journal and come up).
4. **The guest installer, text mode** — `installer.c`, the ISO entry, `tcc.install=auto`,
   `run.sh --install`, `tests/installer/run.sh` (below); and `autarkeia-sync` (a C script):
   `git -C /usr/src/autarkeia pull`, then for each component fetch the pinned commit from
   `upstream` when `sources.lock` changed and re-apply the patch series — the guest-side
   equivalent of `scripts/fetch.sh` + `scripts/patch.sh`.  Both arches, BIOS and UEFI.
5. **Comfort** — the JWM menu entry and mlterm front end; an NVRAM boot entry through efivarfs
   (`Boot####` + `BootOrder`, so firmware that ignores the removable path still finds it);
   `--upgrade`: replace the kernel, the GRUB files and the system files from a newer medium (or
   from a kernel built by the self-hosting tree) while keeping `/etc/passwd`, `/etc/shadow`,
   `/etc/group`, `/etc/hostname`, `/home`, `/root` and `/usr/src/autarkeia`.
6. **Next to another OS** — install into free space or a chosen partition on a disk that already
   has GPT, reuse an existing ESP (add `EFI/autarkeia/grubx64.efi` + an NVRAM entry instead of
   overwriting `EFI/BOOT/`), never touch BIOS boot code there.  Only after stages 1-5 have been
   used on real hardware.

## Tests

- `tests/installer/stage1-boot.sh [--arch ARCH] [--firmware bios|efi]` (stage 1, exists): the
  boot pieces and a hand-made ext4 root on the planned layout, booted to the banner; passes on
  x86_64 and i386, SeaBIOS and OVMF.
- `tests/installer/run.sh [--arch ARCH] [--efi]`: a fresh sparse 12 GiB image marked
  `TCC-INSTALL-DISK` with test passwords (random per run, hashed into the marker block); QEMU 1
  boots the ISO with `tcc.install=auto` and the image attached and must power off with
  "install: done" on serial; QEMU 2 boots only from the image (no CD), must reach the banner with
  "installed on", log in as the new user with the test password, and fail to log in with every
  published image password (root, ada, grace, dennis); QEMU 3 boots it again after writing a file
  in `/home/<user>` from QEMU 2 and checks the file is there.  Matrix: x86_64 SeaBIOS, x86_64 OVMF
  (`OVMF_CODE_4M.fd`), i386 SeaBIOS, i386 on 32-bit OVMF (q35, as `run.sh --efi`).  Disks on
  AHCI, NVMe and IDE in turn, so the `sda`/`nvme0n1p` naming is covered.
- Self-hosting on the installed disk: `build-kernel` runs on the ext4 root (no separate build
  disk needed), the new kernel boots; `git -C /usr/src/autarkeia fetch` and `git log` work over
  HTTPS when the test grants network (QEMU user networking), `git status` is clean after install.
- `install.sh --mode disk --image` (host): the same QEMU 2/3 checks on its output; and the two
  installers' system files compared (`/etc/fstab`, `/etc/passwd` shape, `grub.cfg` minus UUIDs).
- Every QEMU run inside a `systemd-run --user --scope -p MemoryMax=` with a timeout and capped
  output (memory: careful test runs; the host has 6 GB).
- Refusal tests: the installer must refuse an unmarked disk in auto mode, the medium's own disk,
  a disk with a mounted partition, a too-small disk, an empty or published password, and a
  marker block without passwords.
- devices-test and selfhost-test stay green (the initramfs changes are small; the self-hosting
  image grows by git and e2fsprogs).
- Real hardware last: the Acer Aspire that booted the x86_64 ISO on 2026-11-19, on a spare disk.

## GRUB built by tcc (a separate track)

The installer uses GRUB images made by the host's grub-mkimage (stage 1). On 2026-11-27 a trial
build of GRUB 2.14 with tcc (compiler) and tld (linker) was made in a scratch directory to see
how far that is: the x86_64-efi target builds completely (kernel.img and 293 modules), and after
tcc fixes 147 (`__attribute__((ms_abi))`), 148 (8/16-bit PC-relative fields resolved by the
assembler), 149 (the code mode restored for each assembler pass), 150 (`(%base, scale)`), 151
(16-bit addressing) and 152 (forward jumps relaxed to the short form; FIX-LOG.md) the image runs
on OVMF and boots the system: it reads grub.cfg from a FAT partition and loads the x86_64 kernel
and initramfs, which come up to the Autarkeia banner. Since fix 152 the i386-pc boot sector
sources assemble too: boot.S and diskboot.S give 512-byte images byte-identical to GNU as's
(linked at 0x7c00 by GNU ld and, since tld has `-Ttext`, by tld: the same images). Since fix 153 (`-S`) tcc makes the
i386-pc rs_decoder.h, and startup_raw.S assembles with it #included; its decoder part links
byte-identical to gcc + GNU as. Since fix 154 tcc has `-mrtd` and GCC's reading of `cdecl`
(caller pops, registers kept), the i386-pc calling convention. Since fix 155 tcc has
`-mcmodel=large`: the x86_64-efi modules pass GRUB's own module verifier (no filter, no
visibility pragma) and the image still boots. Since fix 156 (`_Pragma`, GCC's integer type
macros) and tld's `strip --strip-unneeded` the wrapper's predefines, `-D_Pragma(x)=` and the
`.stab` removal are gone; GRUB still needs `-D__GNUC__=15 -D__GNUC_MINOR__=3` in its
TARGET_CC (its headers require gcc 5.1 or clang 8 by version macro), as the kernel's tcc-kcc
passes it. Since tld has `-Ttext`/`-N` with GNU ld's default symbols, `strip -o`,
`objcopy --add-section`, `nm -P`, `-mEMU` and `--build-id=none`, the trial's binutils shims
are plain calls of tld and its compiler wrapper passes the link options to tld as they are. Since fix 157 a segment
override equal to the default segment (relocator16.S `%ds:(%si)`) is left out, as GNU as does, and since fix 158 an index without base
or displacement (`(,%esi,4)`, libgcrypt's rijndael-vaes-avx2) is accepted; since fix 159 a jump to a global label of
the section is resolved and shortened as by GNU as, and since fix 160 the string instructions take their operands
(`lodsb (%si), %al`, i386-pc cdboot.S and lnxboot.S), and since fix 161 a shift by 1 takes the 2-byte form
in the assembler and in the code generators (and `sal` exists), and since fix 162 an inline asm memory operand of
a global under `-mcmodel=large` is reached through `movabs`, as GCC does; since fix 163 a plain number before
`(%rip)` is the displacement as GNU as writes it (it was 4 less: the kernel's `_THIS_IP_` is `lea 0(%rip)`), and since
fix 164 a label difference GNU as knows only after relaxation takes the long immediate or displacement, as with
GNU as (cdboot.S and lnxboot.S are byte-identical now); since fix 165 alignment padding in code is GNU as's nops,
and GRUB's relocator sources assemble byte-identical to GNU as too. GRUB's host tools were still
built by gcc.

The i386-pc target as a whole builds with tcc and tld (2026-11-30; configure as for efi, with
`--target=i386 --with-platform=pc` and the i386 tcc): all 294 modules pass GRUB's module verifier,
and boot.img, diskboot.img, cdboot.img, lnxboot.img, pxeboot.img, kernel.img and
lzma_decompress.img are made. Two tld bugs it found are fixed: `strip` without a stripping option
stripped nothing (GNU strip: everything), so kernel.img kept its `.stab` and symbols (253 KB
instead of 72 KB), and the label `decompressor_end` in startup_raw.S's empty `.bss` resolved to
address 0 (GNU ld: where the section would start), so the decompressor jumped nowhere
(tools/tld/README.md). A disk with an MBR, a FAT partition and the image written by hand (boot.img
in the MBR, core.img from sector 1; grub-bios-setup, a host tool, tried to resolve the host's root
partition from the module directory) boots under SeaBIOS through grub.cfg to the i386 kernel and
its Autarkeia banner. Its one obstacle, tcc's decompressor being too big for the room below kernel.img,
is handled by a GRUB patch, patches/grub/workarounds/0002: the decompressor no longer has the
Reed-Solomon decoder, which only repairs a core.img that grub-bios-setup wrote with redundancy codes
into the MBR gap (our installer writes core.img into the BIOS boot partition itself, with no codes).
The decompressor is then 1504 bytes, below the 3584 that fit under kernel.img at the stock 0x9000, so
GRUB keeps upstream's boot layout and its boot.img and core.img mix with other GRUB builds' (an
earlier form of the patch linked kernel.img at 0x9400 instead, which tied core.img to our own boot
files).  With it the image built entirely by tcc and tld boots under SeaBIOS through grub.cfg to the
kernel (rebuilt 2026-12-01 with tcc on mob 79ba990 after fix 176).  The 0x9400 form also booted when
built by gcc + GNU binutils (linked with `-Ttext`: this host's configure picks `--image-base`, with
which GNU ld puts .text after the ELF headers, 0x9074 at the stock 0x9000, and grub-mkimage rejects
the kernel, patch
or not). Not booted yet: the cdboot.img, lnxboot.img and pxeboot.img ways in. The last gap, GRUB's genmoddep.awk calling gawk's
`asorti()` (mawk, the host's awk, and busybox awk stop at it), is a GRUB patch now:
patches/grub/upstreamable/0001 sorts the dependencies with a string insertion sort, and moddep.lst
comes out the same; GRUB is not in sources.lock yet, the trial applies the series to GRUB 2.14.
Every GRUB assembler file compared assembles (or links) byte-identical to GNU as's. Open gaps:

| Gap | Where | Effect on GRUB |
|---|---|---|
| tcc's code for GRUB's Reed-Solomon decoder is 2997 bytes, gcc -Os's 1305 (1237 of tcc's code bytes are frame loads and stores of locals: no register allocator) | tcc code generator | lzma_decompress.img is 4208 bytes, more than the 3584 GRUB leaves at 0x9000; handled by patches/grub/workarounds/0002: the decompressor drops the Reed-Solomon decoder (1504 bytes left), GRUB keeps upstream's layout; a core.img damaged in the MBR gap is not repaired |
| the efiemu runtime is compiled with `-m64 -mcmodel=large` by the i386 TARGET_CC | i386 tcc (no 64-bit code) | configure leaves efiemu out (booting an EFI system from BIOS through GRUB's EFI emulation) |
| GRUB's host tools (grub-mkimage, grub-bios-setup, ...) | built by gcc | not tried with tcc yet |

## Open questions

- git's release and e2fsprogs' release to pin (the latest at the time stage 1 starts).
- Should the image's demo accounts stay in the live ISO at all, now that an installed system
  never has them?  (They are what the live xdm greeter shows; the plan keeps them live-only.)
- Full component history for `autarkeia-sync`: fetch shallow at the pinned commit (as fetch.sh
  does; the kernel is the big one) or deepen on request?  The plan: shallow by default,
  `--deepen` on request.
