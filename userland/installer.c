#!/usr/bin/tcc -run
/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * /usr/sbin/autarkeia-install of the busybox image: installs Autarkeia OS from the boot medium
 * onto a hard disk (docs/INSTALLER.md, stage 4), as the host's install.sh --mode disk does
 * (boot/write-disk.sh): the same layout, payload and system files (the templates of
 * boot/install/, on the medium as /install/templates).  A C script run by tcc, as root.
 *
 *  1. the payload: the boot medium (mounted on /run/boot-medium by firmware-medium, else
 *     searched: every CD and disk as iso9660 or vfat) with boot/bzImage, the system images,
 *     /firmware and /install (the GRUB pieces, checked against their SHA256SUMS, the repository
 *     bundle, the templates);
 *  2. the disk: the whole disks of /sys/block that are not the medium's, have no mounted
 *     partition and are big enough (10 GiB, 4 GiB without the self-hosting tree);
 *  3. confirmed by typing its name (or --yes with --disk; --auto takes only a disk whose first
 *     sector is marked TCC-INSTALL-DISK);
 *  4. the accounts: a new root password and the user's account (asked on the terminal, twice,
 *     no echo, at least 8 characters, none of the live image's published passwords; or, with
 *     --auto, the hashes in the marked sector), stored only as crypt SHA-512 hashes;
 *  5. GPT written here (protective MBR, both headers and tables, CRC32), the partitions
 *     re-read; FAT32, swap, ext4 made (busybox mkfs.vfat and mkswap, e2fsprogs' mke2fs);
 *  6. the system: the images unpacked onto the new root (cpio, as root: the owners and modes
 *     as they are), the firmware, the user's home, the system files, /usr/src/autarkeia
 *     cloned from the bundle by the new system's git (chroot);
 *  7. the boot loader: the ESP filled, MBR bytes 0-439 and core.img at LBA 2048 written;
 *  8. read back and compared, e2fsck -fn on the root, "install: done".
 *
 * Usage: autarkeia-install [--disk NAME] [--yes] [--user NAME] [--hostname NAME] [--swap MIB]
 *                          [--no-selfhost] [--no-firmware] [--no-nvram] [--default N] [--auto] [--list]
 *        autarkeia-install --upgrade [--disk NAME] [--yes] [--auto]   (from the live medium)
 *        autarkeia-install --kernel FILE                              (on the installed system)
 *   --upgrade  a newer system from this medium onto the installed disk: the images, the
 *            firmware, the kernel (the old one kept as /boot/bzImage.prev), GRUB and grub.cfg;
 *            /etc/passwd, shadow, group, hostname, fstab, /home, /root, /usr/src/autarkeia stay
 *   --kernel FILE  a self-built kernel (build-kernel's) onto the running installed system's
 *            ESP, the running one kept as /boot/bzImage.prev (GRUB's last entry)
 *   --alongside [--partition N]  next to another system on a GPT disk (UEFI only): into the
 *            largest free stretch, or partition N reformatted; the disk's ESP shared (our files
 *            in EFI/autarkeia, our own firmware boot entry first); the MBR, EFI/BOOT and the
 *            other partitions are not touched.  --auto finds such a disk by TCC-INSTALL-HERE
 *            (the marker's lines) on its ESP, which is removed after the install
 *   --no-nvram  no UEFI boot entry (by default, booted on UEFI: Boot#### "Autarkeia OS" for the
 *            ESP's \EFI\BOOT image, first in BootOrder)
 *   --auto   the unattended test mode (tcc.install=auto): the one disk marked TCC-INSTALL-DISK,
 *            its marker's root_hash, user, user_hash and options, no questions; powers off
 *            afterwards when run by /init
 * The marker (the disk's first sector, written by the test script): "TCC-INSTALL-DISK\n" and
 * key=value lines: root_hash=, user=, user_hash= (required), hostname=, swap= (MiB),
 * selfhost=0|1, firmware=0|1, default=0-3.
 * A medium without the self-hosting image (an ISO built without --selfhost: the release ISOs)
 * installs the system alone, as with --no-selfhost; a marker with selfhost=1 is refused there.
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <dirent.h>
#include <termios.h>
#include <time.h>
#include <crypt.h>
#include <sys/ioctl.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/sysinfo.h>
#include <sys/statvfs.h>
#include <signal.h>
/* BLKRRPART of <linux/fs.h>: the guest's tcc has musl's headers, not the kernel's */
#define BLKRRPART _IO(0x12, 95)

#define MEDIUM "/run/boot-medium"
#define TARGET "/mnt/target"
#define ESPMNT "/mnt/target/boot/efi"
#define MIB (1024ULL * 1024)

static char medium[256] = MEDIUM;
static int opt_auto, opt_yes, opt_selfhost = 1, opt_firmware = 1, opt_default = 0, opt_list, opt_nvram = 1, opt_upgrade;
static char opt_kernel[256];
static int opt_alongside, opt_partition, layout_alongside;
static long opt_swap = -1;          /* MiB; -1: the default, min(RAM, 2 GiB) */
static char opt_disk[64], opt_user[40], opt_hostname[64] = "autarkeia";
static char root_hash[160], user_hash[160];

static void die(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "install: error: ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    exit(1);
}

static void step(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    printf("install: ");
    vprintf(fmt, ap);
    printf("\n");
    fflush(stdout);
    va_end(ap);
}

static int exists(const char *p) { struct stat st; return stat(p, &st) == 0; }

static int run(char *const argv[])
{
    pid_t pid;
    int st;
    fflush(NULL);
    if ((pid = fork()) == 0) {
        execvp(argv[0], argv);
        fprintf(stderr, "install: cannot run %s: %s\n", argv[0], strerror(errno));
        _exit(127);
    }
    if (pid < 0)
        return 127;
    while (waitpid(pid, &st, 0) < 0)
        if (errno != EINTR)
            return 127;
    return WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st);
}

static int runl(const char *arg0, ...)
{
    char *argv[24];
    int n = 0;
    va_list ap;
    argv[n++] = (char *)arg0;
    va_start(ap, arg0);
    while (n < 23 && (argv[n] = va_arg(ap, char *)))
        n++;
    va_end(ap);
    argv[n] = NULL;
    return run(argv);
}

/* a command line through busybox sh (pipes: gzip -dc | cpio) */
static int sh(const char *fmt, ...)
{
    char cmd[2048];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(cmd, sizeof cmd, fmt, ap);
    va_end(ap);
    return runl("/bin/sh", "-c", cmd, NULL);
}

static char *read_file(const char *path, size_t *lenp)
{
    FILE *f = fopen(path, "r");
    size_t cap = 4096, len = 0, n;
    char *buf;
    if (!f)
        return NULL;
    buf = malloc(cap);
    while ((n = fread(buf + len, 1, cap - len - 1, f)) > 0) {
        len += n;
        if (cap - len < 1024)
            buf = realloc(buf, cap *= 2);
    }
    fclose(f);
    buf[len] = 0;
    if (lenp)
        *lenp = len;
    return buf;
}

static void first_line(const char *path, char *out, size_t len)
{
    FILE *f = fopen(path, "r");
    out[0] = 0;
    if (f) {
        if (fgets(out, len, f))
            out[strcspn(out, "\n")] = 0;
        fclose(f);
    }
}

static void write_file(const char *path, const char *text, int mode)
{
    FILE *f = fopen(path, "w");
    if (!f || fputs(text, f) < 0 || fclose(f) != 0)
        die("cannot write %s: %s", path, strerror(errno));
    chown(path, 0, 0);
    chmod(path, mode);
}

/* ---- the payload ------------------------------------------------------------------------ */

static int is_payload(const char *dir)
{
    char p[300];
    snprintf(p, sizeof p, "%s/install/grub/SHA256SUMS", dir);
    if (!exists(p))
        return 0;
    snprintf(p, sizeof p, "%s/boot/bzImage", dir);
    return exists(p);
}

/* the medium's whole disk ("sr0", "sdb"), for refusing it */
static char medium_disk[64];

static void find_medium(void)
{
    char *m = read_file("/proc/mounts", NULL), *p, dev[200], dir[200];
    DIR *d;
    struct dirent *e;
    /* mounted already (firmware-medium, or an earlier run) */
    if (m && is_payload(MEDIUM)) {
        for (p = strtok(m, "\n"); p; p = strtok(NULL, "\n"))
            if (sscanf(p, "%199s %199s", dev, dir) == 2 && strcmp(dir, MEDIUM) == 0 && strncmp(dev, "/dev/", 5) == 0)
                snprintf(medium_disk, sizeof medium_disk, "%s", dev + 5);
        free(m);
        goto found;
    }
    free(m);
    /* else every CD, disk and partition, read-only: the ISO (iso9660) or a stick made by
     * install.sh --mode files (vfat) */
    mkdir("/run", 0755);
    mkdir(MEDIUM, 0755);
    for (int tries = 0; tries < 10; tries++) {
        if ((d = opendir("/sys/class/block"))) {
            while ((e = readdir(d))) {
                if (e->d_name[0] == '.' || !strncmp(e->d_name, "loop", 4) || !strncmp(e->d_name, "ram", 3) || !strncmp(e->d_name, "zram", 4))
                    continue;
                snprintf(dev, sizeof dev, "/dev/%s", e->d_name);
                if (mount(dev, MEDIUM, "iso9660", MS_RDONLY, NULL) != 0 && mount(dev, MEDIUM, "vfat", MS_RDONLY, NULL) != 0)
                    continue;
                if (is_payload(MEDIUM)) {
                    snprintf(medium_disk, sizeof medium_disk, "%s", e->d_name);
                    closedir(d);
                    goto found;
                }
                umount(MEDIUM);
            }
            closedir(d);
        }
        sleep(2);
    }
    die("no boot medium with /install and /boot/bzImage (boot the ISO, or a stick made by install.sh --mode files)");
found:
    step("payload on %s (%s)", medium, *medium_disk ? medium_disk : "?");
    if (sh("cd %s/install/grub && sha256sum -c -s SHA256SUMS", medium) != 0)
        die("the medium's GRUB pieces do not match their SHA256SUMS");
}

static int medium_has(const char *rel)
{
    char p[300];
    snprintf(p, sizeof p, "%s/%s", medium, rel);
    return exists(p);
}

/* ---- the disks --------------------------------------------------------------------------- */

struct disk { char name[48]; unsigned long long bytes; char model[64]; int removable, mounted, medium; };
/* autarkeia-drives (drives.c) mounts every drive it sees on /media: while the installer runs it
 * is paused (its pause file names this process), so that it lets go of the disks it mounted
 * (a mounted disk cannot be installed onto) and does not mount the partitions made here */
#define DRIVES_PAUSE "/run/autarkeia-drives.pause"
static void resume_drives(void) { unlink(DRIVES_PAUSE); }
static void pause_drives(void)
{
    FILE *f = fopen(DRIVES_PAUSE, "w");
    if (!f)
        return;
    fprintf(f, "%d\n", (int)getpid());
    fclose(f);
    atexit(resume_drives);
    /* when it runs (its PID file names a live process), wait until it says it let go: it
     * writes our PID to its .paused file after unmounting (it looks every second or two) */
    int pid = 0;
    if (!(f = fopen("/run/autarkeia-drives.pid", "r")))
        return;
    if (fscanf(f, "%d", &pid) != 1)
        pid = 0;
    fclose(f);
    for (int i = 0; pid > 0 && kill(pid, 0) == 0 && i < 100; i++) {
        int ack = 0;
        if ((f = fopen("/run/autarkeia-drives.paused", "r"))) {
            if (fscanf(f, "%d", &ack) != 1)
                ack = 0;
            fclose(f);
        }
        if (ack == (int)getpid())
            return;
        usleep(100000);
    }
}

static struct disk disks[32];
static int ndisks;

static void list_disks(void)
{
    DIR *d = opendir("/sys/block");
    struct dirent *e;
    char p[300], v[128], *mounts = read_file("/proc/mounts", NULL);
    ndisks = 0;
    if (!d)
        die("no /sys/block");
    while ((e = readdir(d)) && ndisks < 32) {
        struct disk *k = &disks[ndisks];
        if (e->d_name[0] == '.' || !strncmp(e->d_name, "loop", 4) || !strncmp(e->d_name, "ram", 3)
            || !strncmp(e->d_name, "zram", 4) || !strncmp(e->d_name, "sr", 2) || !strncmp(e->d_name, "fd", 2))
            continue;
        memset(k, 0, sizeof *k);
        snprintf(k->name, sizeof k->name, "%s", e->d_name);
        snprintf(p, sizeof p, "/sys/block/%s/size", e->d_name);
        first_line(p, v, sizeof v);
        k->bytes = strtoull(v, NULL, 10) * 512;
        if (!k->bytes)
            continue;
        snprintf(p, sizeof p, "/sys/block/%s/device/model", e->d_name);
        first_line(p, k->model, sizeof k->model);
        for (char *q = k->model + strlen(k->model); q > k->model && q[-1] == ' '; )
            *--q = 0;
        snprintf(p, sizeof p, "/sys/block/%s/removable", e->d_name);
        first_line(p, v, sizeof v);
        k->removable = v[0] == '1';
        /* a partition of it mounted ("/dev/sda1 /mnt ...", "/dev/nvme0n1p2 ...") */
        snprintf(p, sizeof p, "/dev/%s", k->name);
        for (char *m = mounts; m && (m = strstr(m, p)); m++)
            if ((m == mounts || m[-1] == '\n')) {
                char c = m[strlen(p)];
                if (c == ' ' || (c >= '0' && c <= '9') || c == 'p')
                    k->mounted = 1;
            }
        k->medium = *medium_disk && strncmp(medium_disk, k->name, strlen(k->name)) == 0;
        ndisks++;
    }
    closedir(d);
    free(mounts);
}

static unsigned long long min_bytes(void) { return (opt_selfhost ? 10ULL : 4ULL) * 1024 * MIB; }

static const char *why_not(const struct disk *k)
{
    if (k->medium)
        return "the boot medium";
    if (k->mounted)
        return "a partition is mounted";
    if (k->bytes < min_bytes())
        return opt_selfhost ? "smaller than 10 GiB" : "smaller than 4 GiB";
    return NULL;
}

static void print_disks(void)
{
    for (int i = 0; i < ndisks; i++) {
        const char *w = why_not(&disks[i]);
        printf("  %-10s %7.1f GiB  %-28s%s%s%s\n", disks[i].name, disks[i].bytes / 1073741824.0,
               *disks[i].model ? disks[i].model : "(no model)", disks[i].removable ? "  removable" : "",
               w ? "  -- not offered: " : "", w ? w : "");
    }
}

static struct disk *disk_named(const char *name)
{
    for (int i = 0; i < ndisks; i++)
        if (strcmp(disks[i].name, name) == 0)
            return &disks[i];
    return NULL;
}

/* the marker of the automatic mode: the first sector of the disk */
static char marker[513];

static int read_marker(const char *name)
{
    char dev[80];
    int fd;
    snprintf(dev, sizeof dev, "/dev/%s", name);
    memset(marker, 0, sizeof marker);
    if ((fd = open(dev, O_RDONLY)) < 0)
        return 0;
    if (read(fd, marker, 512) != 512)
        marker[0] = 0;
    close(fd);
    return strncmp(marker, "TCC-INSTALL-DISK\n", 17) == 0;
}

static int marker_value(const char *key, char *out, size_t len)
{
    char k[40];
    char *p, *e;
    snprintf(k, sizeof k, "\n%s=", key);
    if (!(p = strstr(marker, k)))
        return 0;
    p += strlen(k);
    e = p + strcspn(p, "\n");
    snprintf(out, len, "%.*s", (int)(e - p), p);
    return 1;
}

/* ---- questions --------------------------------------------------------------------------- */

static void ask(const char *prompt, char *out, size_t len, int echo)
{
    struct termios t, t0;
    int tty = tcgetattr(0, &t0) == 0;
    printf("%s", prompt);
    fflush(stdout);
    if (tty && !echo) {
        t = t0;
        t.c_lflag &= ~ECHO;
        tcsetattr(0, TCSANOW, &t);
    }
    if (!fgets(out, len, stdin))
        out[0] = 0, exit(1);
    out[strcspn(out, "\r\n")] = 0;
    if (tty && !echo) {
        tcsetattr(0, TCSANOW, &t0);
        printf("\n");
    }
}

static int valid_login(const char *u)
{
    static const char *taken[] = { "root", "tty", "audio", "video", "input", "daemon", "bin", "sys", "nobody", "ada", "grace", "dennis", NULL };
    if (!*u || strlen(u) > 32 || !((*u >= 'a' && *u <= 'z') || *u == '_'))
        return 0;
    for (const char *p = u; *p; p++)
        if (!((*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9') || *p == '_' || *p == '-'))
            return 0;
    for (int i = 0; taken[i]; i++)
        if (!strcmp(u, taken[i]))
            return 0;
    return 1;
}

static int valid_hash(const char *h)
{
    return !strncmp(h, "$6$", 3) && strlen(h) > 20 && !strpbrk(h, ":\n ");
}

/* a hash of one of the live image's published passwords (or of an empty one): crypt() with
 * the hash's own salt gives the hash again */
static int published_hash(const char *h)
{
    static const char *pw[] = { "", "lovelace", "hopper", "ritchie", NULL };
    for (int i = 0; pw[i]; i++) {
        const char *c = crypt(pw[i], h);
        if (c && !strcmp(c, h))
            return 1;
    }
    return 0;
}

/* a password asked twice and hashed: crypt SHA-512 with 16 random salt characters */
static void ask_password(const char *who, char *hash, size_t len)
{
    static const char alphabet[] = "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    char p1[256], p2[256], prompt[128], salt[32] = "$6$";
    unsigned char r[16];
    const char *h;
    int fd;
    for (;;) {
        snprintf(prompt, sizeof prompt, "%s: ", who);
        ask(prompt, p1, sizeof p1, 0);
        snprintf(prompt, sizeof prompt, "%s again: ", who);
        ask(prompt, p2, sizeof p2, 0);
        if (strcmp(p1, p2)) { printf("  the two do not match\n"); continue; }
        if (strlen(p1) < 8) { printf("  at least 8 characters\n"); continue; }
        if (!strcmp(p1, "lovelace") || !strcmp(p1, "hopper") || !strcmp(p1, "ritchie")) {
            printf("  that is a published password of the live image\n");
            continue;
        }
        break;
    }
    if ((fd = open("/dev/urandom", O_RDONLY)) < 0 || read(fd, r, sizeof r) != sizeof r)
        die("no /dev/urandom");
    close(fd);
    for (int i = 0; i < 16; i++)
        salt[3 + i] = alphabet[r[i] & 63];
    salt[19] = '$';
    salt[20] = 0;
    if (!(h = crypt(p1, salt)) || !valid_hash(h))
        die("crypt() failed");
    snprintf(hash, len, "%s", h);
    memset(p1, 0, sizeof p1);
    memset(p2, 0, sizeof p2);
}

/* ---- GPT ---------------------------------------------------------------------------------- */

static uint32_t crc32(const void *data, size_t n)
{
    const unsigned char *p = data;
    uint32_t c = 0xFFFFFFFF;
    while (n--) {
        c ^= *p++;
        for (int k = 0; k < 8; k++)
            c = (c >> 1) ^ (0xEDB88320 & -(c & 1));
    }
    return ~c;
}

static void put16(unsigned char *p, uint16_t v) { p[0] = v; p[1] = v >> 8; }
static void put32(unsigned char *p, uint32_t v) { for (int i = 0; i < 4; i++) p[i] = v >> (8 * i); }
static void put64(unsigned char *p, uint64_t v) { for (int i = 0; i < 8; i++) p[i] = v >> (8 * i); }

/* "C12A7328-F81F-11D2-BA4B-00A0C93EC93B" -> the 16 bytes GPT stores (the first three
 * fields little-endian, the last two as they are) */
static void guid_bytes(const char *s, unsigned char *b)
{
    unsigned char raw[16];
    int n = 0;
    for (const char *p = s; *p && n < 16; p++) {
        if (*p == '-')
            continue;
        sscanf(p, "%2hhx", &raw[n++]);
        p++;
    }
    b[0] = raw[3]; b[1] = raw[2]; b[2] = raw[1]; b[3] = raw[0];
    b[4] = raw[5]; b[5] = raw[4]; b[6] = raw[7]; b[7] = raw[6];
    memcpy(b + 8, raw + 8, 8);
}

/* a random (version 4) GUID, as text and as GPT bytes */
static void random_guid(char *text, unsigned char *b)
{
    unsigned char r[16];
    int fd = open("/dev/urandom", O_RDONLY);
    if (fd < 0 || read(fd, r, 16) != 16)
        die("no /dev/urandom");
    close(fd);
    r[6] = (r[6] & 0x0F) | 0x40;
    r[8] = (r[8] & 0x3F) | 0x80;
    sprintf(text, "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
            r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], r[8], r[9], r[10], r[11], r[12], r[13], r[14], r[15]);
    guid_bytes(text, b);
}

struct part { const char *type, *name; uint64_t first, last; char uuid[40]; unsigned char ub[16]; };

static void pwrite_all(int fd, const void *buf, size_t n, uint64_t off)
{
    if (pwrite(fd, buf, n, off) != (ssize_t)n)
        die("writing the disk at %llu: %s", (unsigned long long)off, strerror(errno));
}

/* protective MBR (boot code area zero: GRUB's comes later), the primary GPT at LBA 1-33, the
 * backup at the end */
static void write_gpt(int fd, uint64_t sectors, struct part *pt, int np, char *disk_guid)
{
    unsigned char mbr[512] = { 0 }, hdr[512], *ents = calloc(128, 128), dg[16];
    uint32_t ecrc;
    if (!ents)
        die("no memory");
    random_guid(disk_guid, dg);
    /* the protective MBR: one partition of type 0xEE over the disk (at most 2^32-1 sectors) */
    mbr[446 + 1] = 0x00; mbr[446 + 2] = 0x02; mbr[446 + 3] = 0x00;
    mbr[446 + 4] = 0xEE;
    mbr[446 + 5] = 0xFF; mbr[446 + 6] = 0xFF; mbr[446 + 7] = 0xFF;
    put32(mbr + 446 + 8, 1);
    put32(mbr + 446 + 12, sectors - 1 > 0xFFFFFFFFULL ? 0xFFFFFFFF : (uint32_t)(sectors - 1));
    mbr[510] = 0x55; mbr[511] = 0xAA;
    pwrite_all(fd, mbr, 512, 0);
    for (int i = 0; i < np; i++) {
        unsigned char *e = ents + 128 * i;
        guid_bytes(pt[i].type, e);
        memcpy(e + 16, pt[i].ub, 16);
        put64(e + 32, pt[i].first);
        put64(e + 40, pt[i].last);
        for (int k = 0; pt[i].name[k] && k < 36; k++)
            put16(e + 56 + 2 * k, (unsigned char)pt[i].name[k]);
    }
    ecrc = crc32(ents, 128 * 128);
    for (int backup = 0; backup < 2; backup++) {
        uint64_t me = backup ? sectors - 1 : 1, other = backup ? 1 : sectors - 1;
        uint64_t tbl = backup ? sectors - 33 : 2;
        memset(hdr, 0, sizeof hdr);
        memcpy(hdr, "EFI PART", 8);
        put32(hdr + 8, 0x00010000);
        put32(hdr + 12, 92);
        put64(hdr + 24, me);
        put64(hdr + 32, other);
        put64(hdr + 40, 34);
        put64(hdr + 48, sectors - 34);
        memcpy(hdr + 56, dg, 16);
        put64(hdr + 72, tbl);
        put32(hdr + 80, 128);
        put32(hdr + 84, 128);
        put32(hdr + 88, ecrc);
        put32(hdr + 16, crc32(hdr, 92));
        pwrite_all(fd, ents, 128 * 128, tbl * 512);
        pwrite_all(fd, hdr, 512, me * 512);
    }
    free(ents);
    fsync(fd);
}

/* the partition node of partition N of DISK, once the kernel has it ("sda3", "nvme0n1p3") */
static int part_node(const char *disk, int n, char *out, size_t len)
{
    char p[300], v[16];
    DIR *d;
    struct dirent *e;
    snprintf(p, sizeof p, "/sys/block/%s", disk);
    if (!(d = opendir(p)))
        return -1;
    while ((e = readdir(d))) {
        if (strncmp(e->d_name, disk, strlen(disk)))
            continue;
        snprintf(p, sizeof p, "/sys/block/%s/%s/partition", disk, e->d_name);
        first_line(p, v, sizeof v);
        if (*v && atoi(v) == n) {
            snprintf(out, len, "/dev/%s", e->d_name);
            closedir(d);
            return exists(out) ? 0 : -1;
        }
    }
    closedir(d);
    return -1;
}

/* ---- the UEFI boot entry ------------------------------------------------------------------- */

/* the ioctls of <linux/fs.h> for efivarfs' immutable files */
#define FS_IOC_GETFLAGS _IOR('f', 1, long)
#define FS_IOC_SETFLAGS _IOW('f', 2, long)
#define FS_IMMUTABLE_FL 0x00000010
#define EFIVARS "/sys/firmware/efi/efivars"
#define GLOBAL_GUID "8be4df61-93ca-11d2-aa0d-00e098032b8c"

/* a variable's data (after efivarfs' 4 attribute bytes); its length, -1 if there is none */
static int efi_read(const char *name, unsigned char *buf, int cap)
{
    char p[200];
    unsigned char tmp[4096];
    int fd, n;
    snprintf(p, sizeof p, EFIVARS "/%s-" GLOBAL_GUID, name);
    if ((fd = open(p, O_RDONLY)) < 0)
        return -1;
    n = read(fd, tmp, sizeof tmp);
    close(fd);
    if (n < 4)
        return -1;
    n -= 4;
    if (n > cap)
        n = cap;
    memcpy(buf, tmp + 4, n);
    return n;
}

/* write a variable (non-volatile, boot and runtime access): one write of attributes + data,
 * after clearing the immutable flag efivarfs puts on existing variables */
static int efi_write(const char *name, const unsigned char *data, int len)
{
    char p[200];
    unsigned char buf[4096];
    long flags;
    int fd, ok;
    snprintf(p, sizeof p, EFIVARS "/%s-" GLOBAL_GUID, name);
    if ((fd = open(p, O_RDONLY)) >= 0) {
        if (ioctl(fd, FS_IOC_GETFLAGS, &flags) == 0 && (flags & FS_IMMUTABLE_FL)) {
            flags &= ~FS_IMMUTABLE_FL;
            ioctl(fd, FS_IOC_SETFLAGS, &flags);
        }
        close(fd);
    }
    put32(buf, 7);      /* EFI_VARIABLE_NON_VOLATILE | BOOTSERVICE_ACCESS | RUNTIME_ACCESS */
    memcpy(buf + 4, data, len);
    if ((fd = open(p, O_WRONLY | O_CREAT, 0644)) < 0)
        return -1;
    ok = write(fd, buf, len + 4) == len + 4;
    close(fd);
    return ok ? 0 : -1;
}

/* Boot#### "Autarkeia OS" for the ESP (partition PARTN, at FIRST, SECTORS long, GPT GUID UB),
 * first in BootOrder; the firmware's other entries stay.  An entry of ours from an earlier
 * install on this partition is reused. */
static int efi_boot_entry(int partn, uint64_t first, uint64_t nsect, const unsigned char *ub, const char *dir)
{
    static const char desc[] = "Autarkeia OS";
    unsigned char opt[512], cur[512], order[512];
    char bits[8], path[80], name[16];
    int n = 0, fplen, num = -1, olen, i;
    if (!exists("/sys/firmware/efi")) {
        step("BIOS boot (no UEFI): no firmware boot entry needed");
        return -1;
    }
    mkdir(EFIVARS, 0755);
    if (!exists(EFIVARS "/BootOrder-" GLOBAL_GUID) && mount("efivarfs", EFIVARS, "efivarfs", 0, NULL) != 0 && errno != EBUSY) {
        step("UEFI: cannot mount efivarfs (%s): no firmware boot entry; the disk boots by the removable path", strerror(errno));
        return -1;
    }
    /* the firmware's word size picks the image: 32-bit UEFI starts BOOTIA32.EFI */
    first_line("/sys/firmware/efi/fw_platform_size", bits, sizeof bits);
    /* DIR: NULL the removable path \EFI\BOOT, else our own directory (an ESP shared with another
     * system: \EFI\autarkeia\grubx64.efi) */
    if (dir)
        snprintf(path, sizeof path, "%s\\%s", dir, strcmp(bits, "32") ? "grubx64.efi" : "grubia32.efi");
    else
        snprintf(path, sizeof path, "\\EFI\\BOOT\\%s", strcmp(bits, "32") ? "BOOTX64.EFI" : "BOOTIA32.EFI");
    /* EFI_LOAD_OPTION: attributes (active), the device path's length, the description
     * (UTF-16, NUL), then the device path: hard drive (GPT partition), file path, end */
    put32(opt, 1);
    n = 6;
    for (i = 0; desc[i]; i++, n += 2)
        put16(opt + n, desc[i]);
    put16(opt + n, 0), n += 2;
    fplen = n;
    opt[n] = 4; opt[n + 1] = 1; put16(opt + n + 2, 42);
    put32(opt + n + 4, partn);
    put64(opt + n + 8, first);
    put64(opt + n + 16, nsect);
    memcpy(opt + n + 24, ub, 16);
    opt[n + 40] = 2;        /* GPT */
    opt[n + 41] = 2;        /* signature: a GUID */
    n += 42;
    {
        int plen = 4 + 2 * (strlen(path) + 1);
        opt[n] = 4; opt[n + 1] = 4; put16(opt + n + 2, plen);
        for (i = 0; path[i]; i++)
            put16(opt + n + 4 + 2 * i, path[i]);
        put16(opt + n + 4 + 2 * i, 0);
        n += plen;
    }
    opt[n] = 0x7f; opt[n + 1] = 0xff; put16(opt + n + 2, 4);
    n += 4;
    put16(opt + 4, n - fplen);
    /* an entry of ours for this partition already (same description and partition GUID), else
     * the first free number */
    for (i = 0; i < 0x100 && num < 0; i++) {
        int l;
        snprintf(name, sizeof name, "Boot%04X", i);
        if ((l = efi_read(name, cur, sizeof cur)) > fplen + 40 && !memcmp(cur + 6, opt + 6, fplen - 6) && !memcmp(cur + fplen + 24, ub, 16))
            num = i;
    }
    for (i = 0; i < 0x100 && num < 0; i++) {
        snprintf(name, sizeof name, "Boot%04X", i);
        if (efi_read(name, cur, sizeof cur) < 0)
            num = i;
    }
    if (num < 0) {
        step("UEFI: no free Boot#### number: no firmware boot entry");
        return -1;
    }
    snprintf(name, sizeof name, "Boot%04X", num);
    if (efi_write(name, opt, n)) {
        step("UEFI: writing %s failed (%s): the disk boots by the removable path", name, strerror(errno));
        return -1;
    }
    /* BootOrder: ours first, the others after it in their order */
    olen = efi_read("BootOrder", cur, sizeof cur);
    put16(order, num);
    n = 2;
    for (i = 0; i + 1 < olen; i += 2)
        if ((cur[i] | cur[i + 1] << 8) != num)
            memcpy(order + n, cur + i, 2), n += 2;
    if (efi_write("BootOrder", order, n)) {
        step("UEFI: writing BootOrder failed (%s)", strerror(errno));
        return -1;
    }
    step("UEFI: firmware boot entry %s \"%s\" (%s on the ESP), first in BootOrder", name, desc, path);
    return 0;
}

/* ---- the templates ------------------------------------------------------------------------ */

struct kv { const char *k; char v[256]; };
static struct kv vals[] = {
    { "ROOT_PARTUUID" }, { "ESP_PARTUUID" }, { "SWAP_LINE" }, { "DEFAULT" }, { "HOSTNAME" }, { "USER" },
    { "USER_UID" }, { "ROOT_HASH" }, { "USER_HASH" }, { "DAYS" }, { "DATE" }, { "VERSION" }, { "DISK_GUID" },
    { "COMMIT" }, { "WORKING" }, { "WRITER" }, { "KERNEL" }, { "LAYOUT" }, { NULL }
};

static void set(const char *k, const char *fmt, ...)
{
    va_list ap;
    for (struct kv *v = vals; v->k; v++)
        if (!strcmp(v->k, k)) {
            va_start(ap, fmt);
            vsnprintf(v->v, sizeof v->v, fmt, ap);
            va_end(ap);
            return;
        }
    die("no template value %s", k);
}

/* the template boot/install/NAME (on the medium) with every @KEY@ replaced; a line that is
 * only an empty @KEY@ is dropped */
static char *fill(const char *name)
{
    char p[300], *t, *out, *o, *line;
    size_t len;
    snprintf(p, sizeof p, "%s/install/templates/%s", medium, name);
    if (!(t = read_file(p, &len)))
        die("no template %s on the medium", p);
    out = o = malloc(len * 4 + 4096);
    for (line = t; *line; ) {
        char *e = strchr(line, '\n'), *s;
        size_t ll = e ? (size_t)(e - line) : strlen(line);
        char *lo = o;
        int only_empty = 0;
        for (s = line; s < line + ll; ) {
            char *a = s[0] == '@' ? memchr(s + 1, '@', line + ll - s - 1) : NULL;
            struct kv *v = NULL;
            if (a) {
                for (v = vals; v->k; v++)
                    if (strlen(v->k) == (size_t)(a - s - 1) && !strncmp(v->k, s + 1, a - s - 1))
                        break;
                if (!v->k)
                    v = NULL;
            }
            if (v) {
                if (s == line && a == line + ll - 1 && !*v->v)
                    only_empty = 1;
                o += sprintf(o, "%s", v->v);
                s = a + 1;
            } else
                *o++ = *s++;
        }
        if (only_empty)
            o = lo;
        else
            *o++ = '\n';
        line = e ? e + 1 : line + ll;
    }
    *o = 0;
    free(t);
    return out;
}

/* ---- the installation -------------------------------------------------------------------- */

static int copy_file(const char *from, const char *to)
{
    return runl("cp", from, to, NULL);
}

static int same(const char *a, const char *b)
{
    return runl("cmp", "-s", a, b, NULL) == 0;
}

/* the new root on P_ROOT: formatted already; mounted on TARGET, the system copied, the template
 * values set (ROOT/ESP/SWAP PARTUUIDs given), the accounts, the repository and the system
 * files written.  It stays mounted; VER gets the release. */
static void populate_root(const char *p_root, const char *root_uuid, const char *esp_uuid, const char *swap_uuid,
                          const char *disk_guid, const char *kernel, const char *layout, char *ver, size_t verlen)
{
    char cmd[600], commit[64] = "?", working[64] = "";
    char *s;
    int i;
    mkdir("/mnt", 0755);
    mkdir(TARGET, 0755);
    if (mount(p_root, TARGET, "ext4", 0, NULL))
        die("cannot mount %s: %s", p_root, strerror(errno));

    step("copying the system%s%s onto %s", opt_selfhost ? ", the self-hosting tree" : "", opt_firmware ? ", the firmware" : "", p_root);
    if (sh("cd %s && gzip -dc %s/boot/initramfs.cpio.gz | cpio -idm 2>/dev/null", TARGET, medium) != 0 && !exists(TARGET "/bin/busybox"))
        die("unpacking the system image failed");
    if (opt_selfhost && sh("cd %s && cpio -idmu < %s/boot/initramfs-selfhost.cpio 2>/dev/null", TARGET, medium) != 0 && !exists(TARGET "/usr/bin/git"))
        die("unpacking the self-hosting image failed");
    if (opt_firmware) {
        mkdir(TARGET "/lib", 0755);
        mkdir(TARGET "/lib/firmware", 0755);
        if (sh("cp -a %s/firmware/. %s/lib/firmware/ && rm -f %s/lib/firmware/.id", medium, TARGET, TARGET))
            die("copying the firmware failed");
    }

    /* the template values */
    s = read_file(TARGET "/etc/os-release", NULL);
    if (s) {
        char *v = strstr(s, "\nVERSION=\"");
        if (v) {
            v += 10;
            snprintf(ver, verlen, "%.*s", (int)strcspn(v, "\""), v);
        }
        free(s);
    }
    set("ROOT_PARTUUID", "%s", root_uuid);
    set("ESP_PARTUUID", "%s", esp_uuid);
    if (*swap_uuid)
        set("SWAP_LINE", "PARTUUID=%s  none       swap  sw                          0 0", swap_uuid);
    else
        set("SWAP_LINE", "%s", "");
    set("DEFAULT", "%d", opt_default);
    set("HOSTNAME", "%s", opt_hostname);
    set("USER", "%s", opt_user);
    set("USER_UID", "1000");
    set("ROOT_HASH", "%s", root_hash);
    set("USER_HASH", "%s", user_hash);
    set("DAYS", "%ld", (long)(time(NULL) / 86400));
    {
        time_t now = time(NULL);
        struct tm *tm = gmtime(&now);
        char d[32];
        strftime(d, sizeof d, "%Y-%m-%dT%H:%M:%SZ", tm);
        set("DATE", "%s", d);
    }
    set("VERSION", "%s", ver);
    set("DISK_GUID", "%s", disk_guid);
    set("WRITER", "autarkeia-install (the guest installer)");
    set("KERNEL", "%s", kernel);
    set("LAYOUT", "%s", layout);

    step("the accounts and the system files (root, %s; host name %s)", opt_user, opt_hostname);
    {   /* the user's home from the demo accounts' desktop skeleton; the demo accounts gone */
        char home[200];
        snprintf(home, sizeof home, TARGET "/home/%s", opt_user);
        mkdir(TARGET "/home", 0755);
        mkdir(home, 0755);
        if (exists(TARGET "/home/ada/Desktop"))
            sh("cp -a %s/home/ada/Desktop %s/", TARGET, home);
        sh("rm -rf %s/home/ada %s/home/grace %s/home/dennis", TARGET, TARGET, TARGET);
        sh("chown -R 1000:1000 %s", home);
        chmod(home, 0755);
    }
    mkdir(TARGET "/boot", 0755);
    mkdir(ESPMNT, 0755);
    if (opt_selfhost) {
        /* the repository with its history: a clone of the bundle by the new system's git */
        mkdir(TARGET "/usr/src", 0755);
        snprintf(cmd, sizeof cmd, "%s/install/repo.bundle", medium);
        if (copy_file(cmd, TARGET "/tmp/repo.bundle"))
            die("copying the repository bundle failed");
        /* the chroot needs /dev (git opens /dev/null) and /proc */
        mkdir(TARGET "/dev", 0755);
        mkdir(TARGET "/proc", 0755);
        mount("devtmpfs", TARGET "/dev", "devtmpfs", 0, NULL);
        mount("proc", TARGET "/proc", "proc", 0, NULL);
        if (runl("chroot", TARGET, "/usr/bin/git", "clone", "-q", "/tmp/repo.bundle", "/usr/src/autarkeia", NULL)
            || runl("chroot", TARGET, "/usr/bin/git", "-C", "/usr/src/autarkeia", "remote", "set-url", "origin",
                    "https://github.com/endotermic/tinycc-os-kernel", NULL))
            die("git clone of the repository bundle failed");
        /* the working copy the ISO was built from (boot/mkiso.sh: refs/autarkeia/working when
         * it had changes not committed): its files restored over the checkout, so that the
         * tree is the one the system was built from, the changes uncommitted as they were */
        if (sh("chroot %s /usr/bin/git -C /usr/src/autarkeia fetch -q /tmp/repo.bundle refs/autarkeia/working 2>/dev/null", TARGET) == 0) {
            FILE *f = popen("chroot " TARGET " /usr/bin/git -C /usr/src/autarkeia rev-parse FETCH_HEAD", "r");
            if (f) {
                if (fgets(working, sizeof working, f))
                    working[strcspn(working, "\n")] = 0;
                pclose(f);
            }
            if (!*working || sh("chroot %s /usr/bin/git -C /usr/src/autarkeia restore --source=%s --worktree -- .", TARGET, working))
                die("restoring the working copy's changes in /usr/src/autarkeia failed");
        }
        unlink(TARGET "/tmp/repo.bundle");
        {
            FILE *f = popen("chroot " TARGET " /usr/bin/git -C /usr/src/autarkeia rev-parse HEAD", "r");
            if (f) {
                if (fgets(commit, sizeof commit, f))
                    commit[strcspn(commit, "\n")] = 0;
                pclose(f);
            }
        }
        umount(TARGET "/proc");
        umount(TARGET "/dev");
    }
    set("COMMIT", "%s", commit);
    set("WORKING", "%s", working);
    {
        static const struct { const char *tmpl, *path; int mode; } files[] = {
            { "passwd.in", TARGET "/etc/passwd", 0644 }, { "group.in", TARGET "/etc/group", 0644 },
            { "shadow.in", TARGET "/etc/shadow", 0600 }, { "fstab.in", TARGET "/etc/fstab", 0644 },
            { "installed.in", TARGET "/etc/autarkeia-installed", 0644 }, { NULL }
        };
        for (i = 0; files[i].tmpl; i++) {
            char *t = fill(files[i].tmpl);
            write_file(files[i].path, t, files[i].mode);
            free(t);
        }
        snprintf(cmd, sizeof cmd, "%s\n", opt_hostname);
        write_file(TARGET "/etc/hostname", cmd, 0644);
    }
}

/* ---- next to another system (stage 6): the disk's own GPT ------------------------------------- */

static uint32_t get32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint64_t get64(const unsigned char *p) { return get32(p) | (uint64_t)get32(p + 4) << 32; }

struct gpt { unsigned char hdr[512]; unsigned char *ents; uint32_t nents, esize; uint64_t sectors, first, last, tbl; };

/* the primary GPT, its header and table CRCs checked; 0 when there is a valid one */
static int gpt_read(int fd, uint64_t sectors, struct gpt *g)
{
    unsigned char h[512];
    uint32_t crc;
    memset(g, 0, sizeof *g);
    if (pread(fd, g->hdr, 512, 512) != 512 || memcmp(g->hdr, "EFI PART", 8) || get32(g->hdr + 12) != 92)
        return -1;
    memcpy(h, g->hdr, 92);
    put32(h + 16, 0);
    if (crc32(h, 92) != get32(g->hdr + 16))
        return -1;
    g->sectors = sectors;
    g->first = get64(g->hdr + 40);
    g->last = get64(g->hdr + 48);
    g->tbl = get64(g->hdr + 72);
    g->nents = get32(g->hdr + 80);
    g->esize = get32(g->hdr + 84);
    if (g->esize != 128 || g->nents == 0 || g->nents > 1024)
        return -1;
    g->ents = malloc(g->nents * g->esize);
    if (!g->ents || pread(fd, g->ents, g->nents * g->esize, g->tbl * 512) != (ssize_t)(g->nents * g->esize))
        return -1;
    crc = crc32(g->ents, g->nents * g->esize);
    return crc == get32(g->hdr + 88) ? 0 : -1;
}

static int gpt_used(const struct gpt *g, int i)
{
    static const unsigned char zero[16];
    return memcmp(g->ents + i * g->esize, zero, 16) != 0;
}

/* both copies written again from the (changed) table: the primary header keeps its fields,
 * the backup is its mirror at the end of the disk */
static void gpt_write(int fd, struct gpt *g)
{
    unsigned char b[512];
    uint64_t alt = get64(g->hdr + 32), btbl = alt - (g->nents * g->esize + 511) / 512;
    put32(g->hdr + 88, crc32(g->ents, g->nents * g->esize));
    put32(g->hdr + 16, 0);
    put32(g->hdr + 16, crc32(g->hdr, 92));
    memcpy(b, g->hdr, 512);
    put64(b + 24, alt);
    put64(b + 32, 1);
    put64(b + 72, btbl);
    put32(b + 16, 0);
    put32(b + 16, crc32(b, 92));
    pwrite_all(fd, g->ents, g->nents * g->esize, g->tbl * 512);
    pwrite_all(fd, g->hdr, 512, 512);
    pwrite_all(fd, g->ents, g->nents * g->esize, btbl * 512);
    pwrite_all(fd, b, 512, alt * 512);
    fsync(fd);
}

/* the largest free stretch inside the usable area, MiB-aligned: [*first, *last]; its size in sectors */
static uint64_t gpt_free(const struct gpt *g, uint64_t *first, uint64_t *last)
{
    uint64_t best = 0, pos = g->first;
    for (;;) {
        uint64_t next = g->last + 1, s, e;
        int found = 0;
        /* the partition starting first at or after pos, or the one pos is inside */
        for (uint32_t i = 0; i < g->nents; i++) {
            uint64_t a, z;
            if (!gpt_used(g, i))
                continue;
            a = get64(g->ents + i * g->esize + 32);
            z = get64(g->ents + i * g->esize + 40);
            if (a <= pos && z >= pos) {
                pos = z + 1;
                found = 1;
                break;
            }
            if (a > pos && a < next)
                next = a;
        }
        if (found)
            continue;
        s = (pos + 2047) / 2048 * 2048;
        e = next == g->last + 1 ? g->last : next - 1;
        e = (e + 1) / 2048 * 2048 - 1;
        if (e > s && e - s + 1 > best) {
            best = e - s + 1;
            *first = s;
            *last = e;
        }
        if (next > g->last)
            break;
        pos = next;
    }
    return best;
}

/* a new entry in the first empty slot; its number (1-based), -1 if the table is full */
static int gpt_add(struct gpt *g, const char *type, const char *name, uint64_t first, uint64_t last, char *uuid)
{
    for (uint32_t i = 0; i < g->nents; i++) {
        unsigned char *e = g->ents + i * g->esize;
        if (gpt_used(g, i))
            continue;
        memset(e, 0, g->esize);
        guid_bytes(type, e);
        random_guid(uuid, e + 16);
        put64(e + 32, first);
        put64(e + 40, last);
        for (int k = 0; name[k] && k < 36; k++)
            put16(e + 56 + 2 * k, (unsigned char)name[k]);
        return i + 1;
    }
    return -1;
}

static void guid_text(const unsigned char *b, char *t)
{
    sprintf(t, "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
            b[3], b[2], b[1], b[0], b[5], b[4], b[7], b[6], b[8], b[9], b[10], b[11], b[12], b[13], b[14], b[15]);
}

/* the partition table re-read; when the kernel refuses (another partition of the disk in use),
 * the new partitions added one by one (BLKPG) */
#define BLKPG _IO(0x12, 105)
struct blkpg_ioctl_arg_ { int op, flags, datalen; void *data; };
struct blkpg_partition_ { long long start, length; int pno; char devname[64], volname[64]; };
static void reread(int fd, const int *nums, const uint64_t *firsts, const uint64_t *lasts, int n)
{
    for (int i = 0; i < 8; i++) {
        if (ioctl(fd, BLKRRPART) == 0)
            return;
        usleep(250000);
    }
    for (int i = 0; i < n; i++) {
        struct blkpg_partition_ bp = { (long long)firsts[i] * 512, (long long)(lasts[i] - firsts[i] + 1) * 512, nums[i] };
        struct blkpg_ioctl_arg_ a = { 1 /* BLKPG_ADD_PARTITION */, 0, sizeof bp, &bp };
        if (ioctl(fd, BLKPG, &a) != 0)
            printf("install: adding partition %d to the kernel's view: %s\n", nums[i], strerror(errno));
    }
}

/* the content of the auto-mode marker file on a disk's ESP (TCC-INSTALL-HERE), into marker[] */
static int esp_marker(const struct disk *k, int *espn)
{
    char dev[80], node[80];
    struct gpt g;
    int fd, found = 0;
    snprintf(dev, sizeof dev, "/dev/%s", k->name);
    if ((fd = open(dev, O_RDONLY)) < 0)
        return 0;
    if (gpt_read(fd, k->bytes / 512, &g) == 0) {
        unsigned char esp[16];
        guid_bytes("C12A7328-F81F-11D2-BA4B-00A0C93EC93B", esp);
        for (uint32_t i = 0; i < g.nents && !found; i++)
            if (gpt_used(&g, i) && !memcmp(g.ents + i * g.esize, esp, 16) && part_node(k->name, i + 1, node, sizeof node) == 0) {
                mkdir("/mnt", 0755);
                mkdir("/mnt/probe", 0755);
                if (mount(node, "/mnt/probe", "vfat", MS_RDONLY, NULL) == 0) {
                    FILE *f = fopen("/mnt/probe/TCC-INSTALL-HERE", "r");
                    if (f) {
                        size_t n = fread(marker + 1, 1, sizeof marker - 2, f);
                        marker[0] = '\n';
                        marker[n + 1] = 0;
                        fclose(f);
                        found = 1;
                        *espn = i + 1;
                    }
                    umount("/mnt/probe");
                }
            }
        free(g.ents);
    }
    close(fd);
    return found;
}

static void alongside(struct disk *k, int part)
{
    char dev[80], p_root[80], p_swap[80] = "", p_esp[80], root_uuid[40], swap_uuid[40] = "", esp_uuid[40], disk_guid[40], ver[128] = "?", buf[400];
    struct gpt g;
    unsigned char esptype[16];
    uint64_t first = 0, last = 0, need = min_bytes() / 512, swap = opt_swap > 0 ? (uint64_t)opt_swap * 2048 : 0, esp_first = 0, esp_size = 0;
    int fd, espn = 0, rootn, swapn = 0, nums[2], n = 0;
    uint64_t firsts[2], lasts[2];
    unsigned char espub[16];
    snprintf(dev, sizeof dev, "/dev/%s", k->name);
    /* only UEFI with its runtime services: the system starts through its own firmware entry;
     * the other system's boot code (MBR, EFI/BOOT) is never touched */
    if (!exists("/sys/firmware/efi"))
        die("installing next to another system needs UEFI: this machine booted by BIOS, whose boot code belongs to the other system");
    mkdir(EFIVARS, 0755);
    if (!exists(EFIVARS "/BootOrder-" GLOBAL_GUID) && mount("efivarfs", EFIVARS, "efivarfs", 0, NULL) != 0 && errno != EBUSY)
        die("installing next to another system needs the firmware's boot entries (efivarfs: %s; a 32-bit kernel on 64-bit UEFI has none)", strerror(errno));
    if ((fd = open(dev, O_RDWR)) < 0)
        die("cannot open %s: %s", dev, strerror(errno));
    if (gpt_read(fd, k->bytes / 512, &g))
        die("%s has no valid GPT: installing next to another system needs a GPT disk (the UEFI layout)", dev);
    guid_bytes("C12A7328-F81F-11D2-BA4B-00A0C93EC93B", esptype);
    for (uint32_t i = 0; i < g.nents; i++)
        if (gpt_used(&g, i) && !memcmp(g.ents + i * g.esize, esptype, 16) && !espn) {
            espn = i + 1;
            esp_first = get64(g.ents + i * g.esize + 32);
            esp_size = get64(g.ents + i * g.esize + 40) - esp_first + 1;
            memcpy(espub, g.ents + i * g.esize + 16, 16);
            guid_text(espub, esp_uuid);
        }
    if (!espn)
        die("%s has no EFI System partition to share", dev);
    guid_text(g.hdr + 56, disk_guid);
    if (part > 0) {
        /* a chosen partition: reformatted as the root (its type and name become ours) */
        unsigned char *e = g.ents + (part - 1) * g.esize;
        if (part > (int)g.nents || !gpt_used(&g, part - 1))
            die("%s has no partition %d", dev, part);
        if (part == espn)
            die("partition %d is the EFI System partition", part);
        first = get64(e + 32);
        last = get64(e + 40);
        if (last - first + 1 < need)
            die("partition %d is %llu MiB, less than the %llu MiB needed", part, (unsigned long long)((last - first + 1) / 2048), (unsigned long long)(need / 2048));
        memset(e, 0, g.esize);
        swap = 0;
    } else if (gpt_free(&g, &first, &last) < need + swap)
        die("%s has no free stretch of %llu MiB (the largest is %llu MiB): make room with the other system's tools, or name a partition with --partition",
            dev, (unsigned long long)((need + swap) / 2048), (unsigned long long)(gpt_free(&g, &first, &last) / 2048));
    if (swap) {
        swapn = gpt_add(&g, "0657FD6D-A4AB-43C4-84E5-0933C84B4F4F", "swap", first, first + swap - 1, swap_uuid);
        nums[n] = swapn, firsts[n] = first, lasts[n++] = first + swap - 1;
        first += swap;
    }
#ifdef __x86_64__
    rootn = gpt_add(&g, "4F68BCE3-E8CD-4DB1-96E7-FBCAF984B709", "autarkeia", first, last, root_uuid);
#else
    rootn = gpt_add(&g, "44479540-F297-41B2-9AF7-D131D5F0458A", "autarkeia", first, last, root_uuid);
#endif
    if (rootn < 0 || (swap && swapn < 0))
        die("the partition table of %s is full", dev);
    nums[n] = rootn, firsts[n] = first, lasts[n++] = last;
    step("next to the other system on %s: %s partition %d, %llu MiB (sectors %llu-%llu)%s; the ESP (partition %d) shared, under EFI/autarkeia",
         dev, part > 0 ? "the chosen" : "a new", rootn, (unsigned long long)((last - first + 1) / 2048),
         (unsigned long long)first, (unsigned long long)last, swap ? ", swap before it" : "", espn);
    gpt_write(fd, &g);
    reread(fd, nums, firsts, lasts, n);
    close(fd);
    free(g.ents);
    for (int i = 0; i < 40 && part_node(k->name, rootn, p_root, sizeof p_root); i++)
        usleep(250000);
    if (part_node(k->name, rootn, p_root, sizeof p_root) || part_node(k->name, espn, p_esp, sizeof p_esp))
        die("the new partition of %s did not appear", dev);
    if (swap && part_node(k->name, swapn, p_swap, sizeof p_swap))
        die("the swap partition did not appear");
    step("formatting %s ext4 autarkeia%s%s", p_root, swap ? ", swap " : "", swap ? p_swap : "");
    if (swap && runl("mkswap", "-L", "swap", p_swap, NULL))
        die("mkswap %s failed", p_swap);
    if (runl("mke2fs", "-q", "-t", "ext4", "-L", "autarkeia", p_root, NULL))
        die("mke2fs %s failed", p_root);
    populate_root(p_root, root_uuid, esp_uuid, swap_uuid, disk_guid, "/EFI/autarkeia/bzImage", "alongside", ver, sizeof ver);

    step("the shared ESP %s: GRUB, the kernel and grub.cfg in EFI/autarkeia (EFI/BOOT and the other system's files stay)", p_esp);
    if (mount(p_esp, ESPMNT, "vfat", 0, NULL))
        die("cannot mount %s: %s", p_esp, strerror(errno));
    {
        struct statvfs sv;
        if (statvfs(ESPMNT, &sv) == 0 && (unsigned long long)sv.f_bavail * sv.f_frsize < 48 * MIB)
            die("the ESP has %llu MiB free, our files need 48", (unsigned long long)sv.f_bavail * sv.f_frsize / MIB);
    }
    if (sh("mkdir -p %s/EFI/autarkeia/grub && cp %s/install/grub/grubx64.efi %s/EFI/autarkeia/ && "
           "{ [ ! -f %s/install/grub/grubia32.efi ] || cp %s/install/grub/grubia32.efi %s/EFI/autarkeia/; } && "
           "cp -r %s/install/grub/modules/. %s/EFI/autarkeia/grub/ && cp %s/boot/bzImage %s/EFI/autarkeia/bzImage",
           ESPMNT, medium, ESPMNT, medium, medium, ESPMNT, medium, ESPMNT, medium, ESPMNT))
        die("filling EFI/autarkeia on the ESP failed");
    {
        char *t = fill("grub.cfg.in");
        write_file(ESPMNT "/EFI/autarkeia/grub/grub.cfg", t, 0644);
        free(t);
        snprintf(buf, sizeof buf, "%s\n", disk_guid);
        write_file(ESPMNT "/EFI/autarkeia/installed", buf, 0644);
    }
    unlink(ESPMNT "/TCC-INSTALL-HERE");
    if (efi_boot_entry(espn, esp_first, esp_size, espub, "\\EFI\\autarkeia"))
        printf("install: WARNING: no firmware boot entry: add one for \\EFI\\autarkeia\\grubx64.efi on the ESP in the firmware's setup,\n"
               "         or the machine keeps starting only the other system\n");
    step("verifying");
    sync();
    {
        int bad = 0;
        snprintf(buf, sizeof buf, "%s/boot/bzImage", medium);
        if (!same(buf, ESPMNT "/EFI/autarkeia/bzImage")) { printf("install: the kernel on the ESP differs\n"); bad = 1; }
        umount(ESPMNT);
        umount(TARGET);
        sync();
        if ((fd = open(dev, O_RDONLY)) < 0 || gpt_read(fd, k->bytes / 512, &g)) { printf("install: the GPT does not read back\n"); bad = 1; }
        if (fd >= 0)
            close(fd);
        if (runl("e2fsck", "-fn", p_root, NULL)) { printf("install: e2fsck -fn %s reports problems\n", p_root); bad = 1; }
        if (bad)
            die("verification failed");
    }
    step("done: Autarkeia OS %s installed next to the other system on %s (partition %d, PARTUUID=%s); remove the medium and reboot",
         ver, dev, rootn, root_uuid);
}

static void install(struct disk *k)
{
    char dev[80], p_esp[80], p_swap[80] = "", p_root[80], disk_guid[40], cmd[600], ver[128] = "?";
    uint64_t sectors = k->bytes / 512, esp = 256 * 2048, swap, root_first, root_last;
    struct part pt[4];
    int np = 0, fd, i;
    struct sysinfo si;

    sysinfo(&si);
    if (opt_swap < 0) {     /* min(RAM, 2 GiB) */
        unsigned long long ram = (unsigned long long)si.totalram * si.mem_unit / MIB;
        opt_swap = ram < 2048 ? (long)ram : 2048;
    }
    swap = (uint64_t)opt_swap * 2048;
    snprintf(dev, sizeof dev, "/dev/%s", k->name);

    /* partitions: 1 BIOS boot at LBA 2048, 2 the ESP, 3 swap (when any), then the root to a MiB
     * boundary before the backup GPT */
    pt[np++] = (struct part){ "21686148-6449-6E6F-744E-656564454649", "BIOS boot", 2048, 4095 };
    pt[np++] = (struct part){ "C12A7328-F81F-11D2-BA4B-00A0C93EC93B", "EFI System", 4096, 4096 + esp - 1 };
    root_first = 4096 + esp;
    if (swap) {
        pt[np++] = (struct part){ "0657FD6D-A4AB-43C4-84E5-0933C84B4F4F", "swap", root_first, root_first + swap - 1 };
        root_first += swap;
    }
    root_last = ((sectors - 34 - root_first) / 2048) * 2048 + root_first - 1;
#ifdef __x86_64__
    pt[np++] = (struct part){ "4F68BCE3-E8CD-4DB1-96E7-FBCAF984B709", "autarkeia", root_first, root_last };
#else
    pt[np++] = (struct part){ "44479540-F297-41B2-9AF7-D131D5F0458A", "autarkeia", root_first, root_last };
#endif
    for (i = 0; i < np; i++)
        random_guid(pt[i].uuid, pt[i].ub);

    step("partitioning %s: GPT, BIOS boot, ESP 256 MiB, swap %ld MiB, root %llu MiB",
         dev, swap ? opt_swap : 0L, (unsigned long long)((root_last - root_first + 1) / 2048));
    if ((fd = open(dev, O_RDWR)) < 0)
        die("cannot open %s: %s", dev, strerror(errno));
    {   /* the old signatures at both ends go (a backup GPT, RAID, file systems at the start) */
        static unsigned char zero[1 << 20];
        pwrite_all(fd, zero, sizeof zero, 0);
        pwrite_all(fd, zero, sizeof zero, k->bytes - sizeof zero);
    }
    write_gpt(fd, sectors, pt, np, disk_guid);
    for (i = 0; i < 20 && ioctl(fd, BLKRRPART) != 0; i++)
        usleep(250000);
    close(fd);
    for (i = 0; i < 40 && (part_node(k->name, 2, p_esp, sizeof p_esp) || part_node(k->name, np, p_root, sizeof p_root)); i++)
        usleep(250000);
    if (part_node(k->name, 2, p_esp, sizeof p_esp) || part_node(k->name, np, p_root, sizeof p_root))
        die("the new partitions of %s did not appear", dev);
    if (swap && part_node(k->name, 3, p_swap, sizeof p_swap))
        die("the swap partition of %s did not appear", dev);

    step("formatting: %s FAT32 AUTARKEIA, %s%s%s ext4 autarkeia", p_esp, swap ? p_swap : "", swap ? " swap, " : "", p_root);
    if (runl("mkfs.vfat", "-F", "32", "-n", "AUTARKEIA", p_esp, NULL))
        die("mkfs.vfat %s failed", p_esp);
    if (swap && runl("mkswap", "-L", "swap", p_swap, NULL))
        die("mkswap %s failed", p_swap);
    if (runl("mke2fs", "-q", "-t", "ext4", "-L", "autarkeia", p_root, NULL))
        die("mke2fs %s failed", p_root);

    populate_root(p_root, pt[np - 1].uuid, pt[1].uuid, swap ? pt[2].uuid : "", disk_guid, "/boot/bzImage", "whole-disk", ver, sizeof ver);

    step("the boot loader: the ESP (GRUB for BIOS and UEFI, the kernel, grub.cfg), MBR boot code, core.img");
    if (mount(p_esp, ESPMNT, "vfat", 0, NULL))
        die("cannot mount %s: %s", p_esp, strerror(errno));
    if (sh("mkdir -p %s/EFI/BOOT %s/boot/grub %s/autarkeia && cp %s/install/grub/BOOTX64.EFI %s/EFI/BOOT/ && "
           "{ [ ! -f %s/install/grub/BOOTIA32.EFI ] || cp %s/install/grub/BOOTIA32.EFI %s/EFI/BOOT/; } && "
           "cp -r %s/install/grub/modules/. %s/boot/grub/ && cp %s/boot/bzImage %s/boot/bzImage",
           ESPMNT, ESPMNT, ESPMNT, medium, ESPMNT, medium, medium, ESPMNT, medium, ESPMNT, medium, ESPMNT))
        die("filling the ESP failed");
    {
        char *g = fill("grub.cfg.in");
        write_file(ESPMNT "/boot/grub/grub.cfg", g, 0644);
        free(g);
        snprintf(cmd, sizeof cmd, "%s\n", disk_guid);
        write_file(ESPMNT "/autarkeia/installed", cmd, 0644);
    }
    {   /* MBR bytes 0-439 (440-511: the disk signature and the protective partition table
         * stay) and core.img at LBA 2048 */
        char mbr[300], core[300];
        snprintf(mbr, sizeof mbr, "%s/install/grub/mbr.bin", medium);
        snprintf(core, sizeof core, "%s/install/grub/core.img", medium);
        if (sh("dd if=%s of=%s bs=440 count=1 conv=notrunc 2>/dev/null && dd if=%s of=%s bs=512 seek=2048 conv=notrunc 2>/dev/null",
               mbr, dev, core, dev))
            die("writing the boot code failed");
    }

    if (opt_nvram)
        (void)efi_boot_entry(2, pt[1].first, pt[1].last - pt[1].first + 1, pt[1].ub, NULL);
    step("verifying");
    sync();
    {
        char a[300];
        int bad = 0;
        snprintf(a, sizeof a, "%s/boot/bzImage", medium);
        if (!same(a, ESPMNT "/boot/bzImage")) { printf("install: the kernel on the ESP differs\n"); bad = 1; }
        snprintf(a, sizeof a, "%s/install/grub/BOOTX64.EFI", medium);
        if (!same(a, ESPMNT "/EFI/BOOT/BOOTX64.EFI")) { printf("install: BOOTX64.EFI differs\n"); bad = 1; }
        if (sh("dd if=%s bs=440 count=1 2>/dev/null | cmp -s - %s/install/grub/mbr.bin", dev, medium)) { printf("install: the MBR boot code differs\n"); bad = 1; }
        if (sh("n=$(wc -c < %s/install/grub/core.img); dd if=%s bs=512 skip=2048 count=$(((n + 511) / 512)) 2>/dev/null | head -c $n | cmp -s - %s/install/grub/core.img",
               medium, dev, medium)) { printf("install: core.img differs\n"); bad = 1; }
        umount(ESPMNT);
        umount(TARGET);
        sync();
        if (runl("e2fsck", "-fn", p_root, NULL)) { printf("install: e2fsck -fn %s reports problems\n", p_root); bad = 1; }
        if (bad)
            die("verification failed");
    }
    step("done: Autarkeia OS %s installed on %s for %s (root PARTUUID=%s); remove the medium and reboot", ver, dev, opt_user, pt[np - 1].uuid);
}

/* ---- --kernel: a new kernel for the running installed system ----------------------------- */

static void kv_from(const char *file, const char *key, char *out, size_t len);
static int kernel_only(void)
{
    char head[0x206], lay[32], k[80], cmd[600];
    int fd = open(opt_kernel, O_RDONLY);
    /* the kernel's place on the ESP: boot/ (a whole disk) or EFI/autarkeia/ (next to another system) */
    kv_from("/etc/autarkeia-installed", "layout=", lay, sizeof lay);
    snprintf(k, sizeof k, "/boot/efi/%s/bzImage", strcmp(lay, "alongside") ? "boot" : "EFI/autarkeia");
    if (!exists("/etc/autarkeia-installed") || !exists(k))
        die("--kernel is for an installed system with its ESP on /boot/efi (this is %s)", exists("/etc/autarkeia-installed") ? "one without its kernel on /boot/efi" : "not an installed system");
    if (fd < 0 || read(fd, head, sizeof head) != sizeof head || memcmp(head + 0x202, "HdrS", 4))
        die("%s is not a Linux bzImage", opt_kernel);
    close(fd);
    step("the kernel %s onto the ESP; the running one kept as /boot/bzImage.prev (GRUB's last entry)", opt_kernel);
    snprintf(cmd, sizeof cmd, "cp %s %s.prev && cp '%s' %s.new && mv %s.new %s && sync", k, k, opt_kernel, k, k, k);
    if (sh("%s", cmd))
        die("copying the kernel failed");
    if (!same(opt_kernel, k))
        die("the kernel on the ESP differs from %s", opt_kernel);
    step("done: the next boot starts it; GRUB's last entry starts the previous kernel");
    return 0;
}

/* ---- --upgrade: a newer system from the medium onto an installed disk ---------------------- */

/* the partition of DISK whose GPT name is NAME ("/dev/sda4"); 0 if found */
static int part_by_name(const char *disk, const char *pname, char *out, size_t len, int *num)
{
    char p[300], v[64];
    DIR *d;
    struct dirent *e;
    snprintf(p, sizeof p, "/sys/block/%s", disk);
    if (!(d = opendir(p)))
        return -1;
    while ((e = readdir(d))) {
        FILE *f;
        char line[200];
        if (strncmp(e->d_name, disk, strlen(disk)))
            continue;
        snprintf(p, sizeof p, "/sys/block/%s/%s/uevent", disk, e->d_name);
        v[0] = 0;
        if ((f = fopen(p, "r"))) {
            while (fgets(line, sizeof line, f)) {
                line[strcspn(line, "\n")] = 0;
                if (!strncmp(line, "PARTNAME=", 9))
                    snprintf(v, sizeof v, "%s", line + 9);
                if (!strncmp(line, "PARTN=", 6) && num)
                    *num = atoi(line + 6);
            }
            fclose(f);
        }
        if (!strcmp(v, pname)) {
            snprintf(out, len, "/dev/%s", e->d_name);
            closedir(d);
            return 0;
        }
    }
    closedir(d);
    return -1;
}

/* an installed disk: an "EFI System" partition with /autarkeia/installed and an "autarkeia" one */
/* the disk's EFI System partition by its GPT type (a shared one has the other system's name) */
static int esp_of(const struct disk *k, char *node, size_t len, int *num)
{
    char dev[80];
    struct gpt g;
    unsigned char t[16];
    int fd, found = -1;
    snprintf(dev, sizeof dev, "/dev/%s", k->name);
    if ((fd = open(dev, O_RDONLY)) < 0)
        return -1;
    guid_bytes("C12A7328-F81F-11D2-BA4B-00A0C93EC93B", t);
    if (gpt_read(fd, k->bytes / 512, &g) == 0) {
        for (uint32_t i = 0; i < g.nents && found < 0; i++)
            if (gpt_used(&g, i) && !memcmp(g.ents + i * g.esize, t, 16) && part_node(k->name, i + 1, node, len) == 0) {
                found = 0;
                if (num)
                    *num = i + 1;
            }
        free(g.ents);
    }
    close(fd);
    return found;
}

/* an installed disk: an ESP with our marker (/autarkeia/installed, or /EFI/autarkeia/installed
 * on a shared one) and an "autarkeia" partition; *alongside_out says which */
static int is_installed_disk2(const struct disk *k, int *alongside_out)
{
    char esp[80], root[80];
    int ok = 0;
    if (k->medium || k->mounted || esp_of(k, esp, sizeof esp, NULL) || part_by_name(k->name, "autarkeia", root, sizeof root, NULL))
        return 0;
    mkdir("/mnt", 0755);
    mkdir("/mnt/probe", 0755);
    if (mount(esp, "/mnt/probe", "vfat", MS_RDONLY, NULL) == 0) {
        if (exists("/mnt/probe/EFI/autarkeia/installed"))
            ok = 1, *alongside_out = 1;
        else if (exists("/mnt/probe/autarkeia/installed"))
            ok = 1, *alongside_out = 0;
        umount("/mnt/probe");
    }
    return ok;
}

static int is_installed_disk(const struct disk *k)
{
    int a;
    return is_installed_disk2(k, &a);
}

static void kv_from(const char *file, const char *key, char *out, size_t len)
{
    char *t = read_file(file, NULL), k[64], *p;
    out[0] = 0;
    snprintf(k, sizeof k, "%s", key);
    for (p = t; p && (p = strstr(p, k)); p++)
        if (p == t || p[-1] == '\n' || p[-1] == ' ') {
            p += strlen(k);
            snprintf(out, len, "%.*s", (int)strcspn(p, " \n"), p);
            break;
        }
    free(t);
}

static int upgrade(struct disk *k)
{
    char dev[80], p_esp[80], p_root[80], keep[] = "/tmp/autarkeia-keep", v[256], ver[128] = "?", commit[64] = "?";
    int espn = 2, rc;
    static const char *kept[] = { "etc/passwd", "etc/shadow", "etc/group", "etc/hostname", "etc/fstab", "etc/autarkeia-installed", NULL };
    snprintf(dev, sizeof dev, "/dev/%s", k->name);
    if (!is_installed_disk2(k, &layout_alongside) || esp_of(k, p_esp, sizeof p_esp, &espn) || part_by_name(k->name, "autarkeia", p_root, sizeof p_root, NULL))
        die("%s has no ESP and autarkeia root partition", dev);
    step("upgrading the system on %s (root %s, ESP %s): the accounts, host name, /home, /root and /usr/src/autarkeia stay", dev, p_root, p_esp);
    rc = runl("e2fsck", "-p", p_root, NULL);
    if (rc >= 4)
        die("e2fsck %s found errors it could not correct: run it by hand first", p_root);
    mkdir("/mnt", 0755);
    mkdir(TARGET, 0755);
    if (mount(p_root, TARGET, "ext4", 0, NULL))
        die("cannot mount %s: %s", p_root, strerror(errno));
    if (!exists(TARGET "/etc/autarkeia-installed"))
        die("%s has no /etc/autarkeia-installed: not an installed Autarkeia OS", p_root);
    sh("rm -rf %s && mkdir -p %s/etc", keep, keep);
    for (int i = 0; kept[i]; i++)
        if (sh("[ ! -e %s/%s ] || cp -a %s/%s %s/%s", TARGET, kept[i], TARGET, kept[i], keep, kept[i]))
            die("saving /%s failed", kept[i]);
    kv_from(TARGET "/etc/autarkeia-installed", "root_partuuid=", v, sizeof v);
    set("ROOT_PARTUUID", "%s", v);
    {   /* the ESP's PARTUUID and the default entry, from the installed fstab and grub.cfg */
        char *f = read_file(TARGET "/etc/fstab", NULL), *q = f ? strstr(f, "/boot/efi") : NULL, *b = q;
        while (b && b > f && b[-1] != '\n')
            b--;
        if (b && !strncmp(b, "PARTUUID=", 9))
            set("ESP_PARTUUID", "%.*s", (int)strcspn(b + 9, " \t"), b + 9);
        free(f);
    }
    step("unpacking the new system%s over it", opt_selfhost ? " and the self-hosting image" : "");
    if (sh("cd %s && gzip -dc %s/boot/initramfs.cpio.gz | cpio -idmu 2>/dev/null", TARGET, medium) && !exists(TARGET "/bin/busybox"))
        die("unpacking the system image failed");
    if (opt_selfhost && sh("cd %s && cpio -idmu < %s/boot/initramfs-selfhost.cpio 2>/dev/null", TARGET, medium))
        die("unpacking the self-hosting image failed");
    if (opt_firmware && sh("mkdir -p %s/lib/firmware && cp -a %s/firmware/. %s/lib/firmware/ && rm -f %s/lib/firmware/.id", TARGET, medium, TARGET, TARGET))
        die("copying the firmware failed");
    for (int i = 0; kept[i]; i++)
        sh("[ ! -e %s/%s ] || cp -a %s/%s %s/%s", keep, kept[i], keep, kept[i], TARGET, kept[i]);
    sh("rm -rf %s/home/ada %s/home/grace %s/home/dennis %s", TARGET, TARGET, TARGET, keep);
    {
        char *s2 = read_file(TARGET "/etc/os-release", NULL), *q;
        if (s2 && (q = strstr(s2, "\nVERSION=\"")))
            snprintf(ver, sizeof ver, "%.*s", (int)strcspn(q + 10, "\""), q + 10);
        free(s2);
    }
    {   /* the record: when, to what */
        FILE *f = fopen(TARGET "/etc/autarkeia-installed", "a");
        time_t now = time(NULL);
        char d[32];
        strftime(d, sizeof d, "%Y-%m-%dT%H:%M:%SZ", gmtime(&now));
        if (f) {
            fprintf(f, "upgraded=%s version=%s\n", d, ver);
            fclose(f);
        }
    }
    step("the boot loader: the new kernel (the old one kept as /boot/bzImage.prev), GRUB, grub.cfg");
    mkdir(ESPMNT, 0755);
    if (mount(p_esp, ESPMNT, "vfat", 0, NULL))
        die("cannot mount %s: %s", p_esp, strerror(errno));
    /* the layout: a whole disk (boot/, EFI/BOOT, the MBR's boot code and core.img are ours) or
     * next to another system (EFI/autarkeia only; EFI/BOOT and the boot code are the other's) */
    const char *kdir = layout_alongside ? "EFI/autarkeia" : "boot", *gdir = layout_alongside ? "EFI/autarkeia/grub" : "boot/grub";
    set("KERNEL", "/%s/bzImage", kdir);
    snprintf(v, sizeof v, "%s/%s/grub.cfg", ESPMNT, gdir);
    {
        char d[16];
        kv_from(v, "set default=", d, sizeof d);
        set("DEFAULT", "%s", *d ? d : "0");
    }
    if (sh("cp %s/%s/bzImage %s/%s/bzImage.prev && cp %s/boot/bzImage %s/%s/bzImage && cp -r %s/install/grub/modules/. %s/%s/",
           ESPMNT, kdir, ESPMNT, kdir, medium, ESPMNT, kdir, medium, ESPMNT, gdir))
        die("updating the ESP failed");
    if (layout_alongside
        ? sh("cp %s/install/grub/grubx64.efi %s/EFI/autarkeia/ && { [ ! -f %s/install/grub/grubia32.efi ] || cp %s/install/grub/grubia32.efi %s/EFI/autarkeia/; }",
             medium, ESPMNT, medium, medium, ESPMNT)
        : sh("cp %s/install/grub/BOOTX64.EFI %s/EFI/BOOT/ && { [ ! -f %s/install/grub/BOOTIA32.EFI ] || cp %s/install/grub/BOOTIA32.EFI %s/EFI/BOOT/; }",
             medium, ESPMNT, medium, medium, ESPMNT))
        die("updating the GRUB image on the ESP failed");
    {
        char *g = fill("grub.cfg.in");
        write_file(v, g, 0644);
        free(g);
    }
    if (!layout_alongside && sh("dd if=%s/install/grub/mbr.bin of=%s bs=440 count=1 conv=notrunc 2>/dev/null && dd if=%s/install/grub/core.img of=%s bs=512 seek=2048 conv=notrunc 2>/dev/null",
           medium, dev, medium, dev))
        die("writing the boot code failed");
    if (opt_nvram) {
        char p[300], v2[64];
        unsigned long long first = 0, size = 0;
        unsigned char ub[16];
        snprintf(p, sizeof p, "/sys/class/block/%s/start", p_esp + 5);
        first_line(p, v2, sizeof v2);
        first = strtoull(v2, NULL, 10);
        snprintf(p, sizeof p, "/sys/class/block/%s/size", p_esp + 5);
        first_line(p, v2, sizeof v2);
        size = strtoull(v2, NULL, 10);
        for (struct kv *x = vals; x->k; x++)
            if (!strcmp(x->k, "ESP_PARTUUID") && *x->v) {
                guid_bytes(x->v, ub);
                (void)efi_boot_entry(espn, first, size, ub, layout_alongside ? "\\EFI\\autarkeia" : NULL);
            }
    }
    step("verifying");
    sync();
    {
        char a[300];
        int bad = 0;
        char b[300];
        snprintf(a, sizeof a, "%s/boot/bzImage", medium);
        snprintf(b, sizeof b, "%s/%s/bzImage", ESPMNT, kdir);
        if (!same(a, b)) { printf("install: the kernel on the ESP differs\n"); bad = 1; }
        umount(ESPMNT);
        umount(TARGET);
        sync();
        if (runl("e2fsck", "-fn", p_root, NULL)) { printf("install: e2fsck -fn %s reports problems\n", p_root); bad = 1; }
        if (bad)
            die("verification failed");
    }
    (void)commit;
    step("done: upgraded %s to Autarkeia OS %s; remove the medium and reboot", dev, ver);
    return 0;
}

int main(int argc, char **argv)
{
    struct disk *k = NULL;
    char a[256];
    for (int i = 1; i < argc; i++) {
        const char *o = argv[i];
        const char *v = i + 1 < argc ? argv[i + 1] : NULL;
        if (!strcmp(o, "--auto")) opt_auto = 1;
        else if (!strcmp(o, "--yes")) opt_yes = 1;
        else if (!strcmp(o, "--list")) opt_list = 1;
        else if (!strcmp(o, "--no-selfhost")) opt_selfhost = 0;
        else if (!strcmp(o, "--no-firmware")) opt_firmware = 0;
        else if (!strcmp(o, "--no-nvram")) opt_nvram = 0;
        else if (!strcmp(o, "--upgrade")) opt_upgrade = 1;
        else if (!strcmp(o, "--alongside")) opt_alongside = 1;
        else if (!strcmp(o, "--partition") && v) opt_alongside = 1, opt_partition = atoi(argv[++i]);
        else if (!strcmp(o, "--kernel") && v) snprintf(opt_kernel, sizeof opt_kernel, "%s", argv[++i]);
        else if (!strcmp(o, "--disk") && v) snprintf(opt_disk, sizeof opt_disk, "%s", argv[++i]);
        else if (!strcmp(o, "--user") && v) snprintf(opt_user, sizeof opt_user, "%s", argv[++i]);
        else if (!strcmp(o, "--hostname") && v) snprintf(opt_hostname, sizeof opt_hostname, "%s", argv[++i]);
        else if (!strcmp(o, "--swap") && v) opt_swap = atol(argv[++i]);
        else if (!strcmp(o, "--default") && v) opt_default = atoi(argv[++i]);
        else {
            printf("usage: autarkeia-install [--disk NAME] [--yes] [--user NAME] [--hostname NAME] [--swap MIB]\n"
                   "                         [--no-selfhost] [--no-firmware] [--no-nvram] [--default 0-3] [--auto] [--list]\n"
                   "       autarkeia-install --alongside [--partition N] [--disk NAME] ...  (next to another system, UEFI)\n"
                   "       autarkeia-install --upgrade [--disk NAME] [--yes] [--auto]\n"
                   "       autarkeia-install --kernel FILE\n"
                   "installs Autarkeia OS from the boot medium onto a whole disk (docs/INSTALLER.md)\n");
            return strcmp(o, "-h") && strcmp(o, "--help") ? 2 : 0;
        }
    }
    if (getuid() != 0)
        die("run it as root (su)");
    setenv("PATH", "/usr/sbin:/usr/bin:/sbin:/bin", 1);
    if (*opt_kernel)
        return kernel_only();
    /* the running system is an installed one: its own disk cannot be installed onto or upgraded
     * while it runs from it */
    if (exists("/etc/autarkeia-installed") && !opt_list)
        die("this is an installed system: to upgrade it, boot a newer ISO and choose \"Install Autarkeia OS to a hard disk\" (then\n"
            "  autarkeia-install --upgrade), or put a self-built kernel in place with  autarkeia-install --kernel FILE");
    pause_drives();
    find_medium();
    /* a medium without the self-hosting image (the release ISOs): the system alone, in every
     * mode; only a marker that asks for the tree (selfhost=1, below) is refused */
    if (opt_selfhost && !medium_has("boot/initramfs-selfhost.cpio")) {
        printf("install: the medium has no self-hosting image: installing without the self-hosting tree\n");
        opt_selfhost = 0;
    }
    if (opt_firmware && !medium_has("firmware"))
        opt_firmware = 0;
    list_disks();
    if (opt_list) {
        print_disks();
        return 0;
    }

    /* --upgrade: an installed disk (with --auto: the only one) */
    if (opt_upgrade) {
        if (*opt_disk) {
            if (!(k = disk_named(opt_disk)) || !is_installed_disk(k))
                die("%s is not a disk with an installed Autarkeia OS", opt_disk);
        } else
            for (int i = 0; i < ndisks; i++)
                if (is_installed_disk(&disks[i])) {
                    if (k)
                        die("more than one disk has an installed system: name one with --disk");
                    k = &disks[i];
                }
        if (!k)
            die("no disk with an installed Autarkeia OS");
        if (!opt_auto && !opt_yes) {
            printf("\nUpgrade the Autarkeia OS on %s (%.1f GiB, %s) from this medium?  The accounts, host name,\n"
                   "/home, /root and /usr/src/autarkeia stay; the system files are replaced.\n", k->name, k->bytes / 1073741824.0, *k->model ? k->model : "no model");
            ask("Type the disk's name to go on: ", a, sizeof a, 1);
            if (strcmp(a, k->name))
                die("not confirmed, nothing written");
        }
        return upgrade(k);
    }
    /* the disk */
    if (opt_auto) {
        for (int i = 0; i < ndisks; i++)
            if (!why_not(&disks[i]) && read_marker(disks[i].name)) {
                if (k)
                    die("more than one disk is marked TCC-INSTALL-DISK");
                k = &disks[i];
            }
        /* else a disk with another system whose ESP holds TCC-INSTALL-HERE: next to it */
        if (!k) {
            int espn;
            for (int i = 0; i < ndisks; i++)
                if (!disks[i].medium && !disks[i].mounted && esp_marker(&disks[i], &espn)) {
                    if (k)
                        die("more than one disk has TCC-INSTALL-HERE on its ESP");
                    k = &disks[i];
                    opt_alongside = 1;
                }
            if (k)
                esp_marker(k, &espn);
        }
        if (!k)
            die("--auto: no disk marked TCC-INSTALL-DISK (and free, and big enough)");
        if (!opt_alongside)
            read_marker(k->name);
        if (!marker_value("root_hash", root_hash, sizeof root_hash) || !marker_value("user", opt_user, sizeof opt_user)
            || !marker_value("user_hash", user_hash, sizeof user_hash))
            die("--auto: the marker of %s lacks root_hash, user or user_hash", k->name);
        if (marker_value("hostname", a, sizeof a)) snprintf(opt_hostname, sizeof opt_hostname, "%s", a);
        if (marker_value("swap", a, sizeof a)) opt_swap = atol(a);
        if (marker_value("selfhost", a, sizeof a) && (opt_selfhost = atoi(a)) && !medium_has("boot/initramfs-selfhost.cpio"))
            die("--auto: the marker of %s asks for the self-hosting tree (selfhost=1), and the medium has no self-hosting image", k->name);
        if (marker_value("firmware", a, sizeof a)) opt_firmware = atoi(a) && medium_has("firmware");
        if (marker_value("default", a, sizeof a)) opt_default = atoi(a);
        if (!valid_login(opt_user) || !valid_hash(root_hash) || !valid_hash(user_hash))
            die("--auto: the marker's user or hashes are not valid");
        if (published_hash(root_hash) || published_hash(user_hash))
            die("--auto: a password of the marker is empty or one of the live image's published ones");
        step("automatic mode: disk %s (%s), user %s", k->name, opt_alongside ? "its ESP marked TCC-INSTALL-HERE: next to the system on it" : "marked", opt_user);
    } else {
        if (!*opt_disk) {
            printf("Disks:\n");
            print_disks();
            ask("Install onto which disk (its name, e.g. sda)? ", opt_disk, sizeof opt_disk, 1);
        }
        if (!(k = disk_named(opt_disk)))
            die("no disk %s", opt_disk);
        if (opt_alongside ? (k->medium || k->mounted) : why_not(k) != NULL)
            die("%s cannot be used: %s", k->name, k->medium ? "the boot medium" : k->mounted ? "a partition is mounted" : why_not(k));
        if (opt_alongside) {
            if (opt_partition)
                printf("\nPartition %d of %s will be reformatted for Autarkeia OS (everything on it lost); the other\n"
                       "partitions, the ESP's other files and the firmware's other boot entries stay.\n", opt_partition, k->name);
            else
                printf("\nAutarkeia OS goes into the largest free stretch of %s; its partitions, the ESP's files and the\n"
                       "firmware's other boot entries stay (ours is added first in the boot order).\n", k->name);
        } else
            printf("\nEverything on %s (%.1f GiB, %s) will be lost.\n", k->name, k->bytes / 1073741824.0, *k->model ? k->model : "no model");
        if (!opt_yes) {
            ask("Type the disk's name to go on: ", a, sizeof a, 1);
            if (strcmp(a, k->name))
                die("not confirmed, nothing written");
        }
        printf("\nThe installed system gets a new root password and your own account (the live image's\n"
               "demo accounts and their published passwords are not installed).\n");
        while (!valid_login(opt_user)) {
            if (*opt_user)
                printf("  '%s' is not a login name (a-z, 0-9, _ and -) or is taken\n", opt_user);
            ask("Your login name: ", opt_user, sizeof opt_user, 1);
        }
        ask_password("New root password", root_hash, sizeof root_hash);
        snprintf(a, sizeof a, "Password for %s", opt_user);
        ask_password(a, user_hash, sizeof user_hash);
        if (!opt_yes) {
            ask("Host name [autarkeia]: ", a, sizeof a, 1);
            if (*a)
                snprintf(opt_hostname, sizeof opt_hostname, "%s", a);
        }
    }
    if (opt_default < 0 || opt_default > 3)
        opt_default = 0;
    for (const char *p = opt_hostname; *p; p++)
        if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') || *p == '-'))
            die("host name '%s': letters, digits and - only", opt_hostname);
    if (opt_alongside)
        alongside(k, opt_partition);
    else
        install(k);
    return 0;
}
