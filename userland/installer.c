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
 *                          [--no-selfhost] [--no-firmware] [--default N] [--auto] [--list]
 *   --auto   the unattended test mode (tcc.install=auto): the one disk marked TCC-INSTALL-DISK,
 *            its marker's root_hash, user, user_hash and options, no questions; powers off
 *            afterwards when run by /init
 * The marker (the disk's first sector, written by the test script): "TCC-INSTALL-DISK\n" and
 * key=value lines: root_hash=, user=, user_hash= (required), hostname=, swap= (MiB),
 * selfhost=0|1, firmware=0|1, default=0-3.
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
/* BLKRRPART of <linux/fs.h>: the guest's tcc has musl's headers, not the kernel's */
#define BLKRRPART _IO(0x12, 95)

#define MEDIUM "/run/boot-medium"
#define TARGET "/mnt/target"
#define ESPMNT "/mnt/target/boot/efi"
#define MIB (1024ULL * 1024)

static char medium[256] = MEDIUM;
static int opt_auto, opt_yes, opt_selfhost = 1, opt_firmware = 1, opt_default = 0, opt_list;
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

/* ---- the templates ------------------------------------------------------------------------ */

struct kv { const char *k; char v[256]; };
static struct kv vals[] = {
    { "ROOT_PARTUUID" }, { "ESP_PARTUUID" }, { "SWAP_LINE" }, { "DEFAULT" }, { "HOSTNAME" }, { "USER" },
    { "USER_UID" }, { "ROOT_HASH" }, { "USER_HASH" }, { "DAYS" }, { "DATE" }, { "VERSION" }, { "DISK_GUID" },
    { "COMMIT" }, { "WRITER" }, { NULL }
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

static void install(struct disk *k)
{
    char dev[80], p_esp[80], p_swap[80] = "", p_root[80], disk_guid[40], cmd[600], commit[64] = "?", ver[128] = "?";
    uint64_t sectors = k->bytes / 512, esp = 256 * 2048, swap, root_first, root_last;
    struct part pt[4];
    int np = 0, fd, i;
    struct sysinfo si;
    char *s;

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
            snprintf(ver, sizeof ver, "%.*s", (int)strcspn(v, "\""), v);
        }
        free(s);
    }
    set("ROOT_PARTUUID", "%s", pt[np - 1].uuid);
    set("ESP_PARTUUID", "%s", pt[1].uuid);
    if (swap)
        set("SWAP_LINE", "PARTUUID=%s  none       swap  sw                          0 0", pt[2].uuid);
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
        else if (!strcmp(o, "--disk") && v) snprintf(opt_disk, sizeof opt_disk, "%s", argv[++i]);
        else if (!strcmp(o, "--user") && v) snprintf(opt_user, sizeof opt_user, "%s", argv[++i]);
        else if (!strcmp(o, "--hostname") && v) snprintf(opt_hostname, sizeof opt_hostname, "%s", argv[++i]);
        else if (!strcmp(o, "--swap") && v) opt_swap = atol(argv[++i]);
        else if (!strcmp(o, "--default") && v) opt_default = atoi(argv[++i]);
        else {
            printf("usage: autarkeia-install [--disk NAME] [--yes] [--user NAME] [--hostname NAME] [--swap MIB]\n"
                   "                         [--no-selfhost] [--no-firmware] [--default 0-3] [--auto] [--list]\n"
                   "installs Autarkeia OS from the boot medium onto a whole disk (docs/INSTALLER.md)\n");
            return strcmp(o, "-h") && strcmp(o, "--help") ? 2 : 0;
        }
    }
    if (getuid() != 0)
        die("run it as root (su)");
    setenv("PATH", "/usr/sbin:/usr/bin:/sbin:/bin", 1);
    find_medium();
    if (opt_selfhost && !medium_has("boot/initramfs-selfhost.cpio")) {
        if (opt_auto || opt_yes)
            die("the medium has no self-hosting image (use --no-selfhost)");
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

    /* the disk */
    if (opt_auto) {
        for (int i = 0; i < ndisks; i++)
            if (!why_not(&disks[i]) && read_marker(disks[i].name)) {
                if (k)
                    die("more than one disk is marked TCC-INSTALL-DISK");
                k = &disks[i];
            }
        if (!k)
            die("--auto: no disk marked TCC-INSTALL-DISK (and free, and big enough)");
        read_marker(k->name);
        if (!marker_value("root_hash", root_hash, sizeof root_hash) || !marker_value("user", opt_user, sizeof opt_user)
            || !marker_value("user_hash", user_hash, sizeof user_hash))
            die("--auto: the marker of %s lacks root_hash, user or user_hash", k->name);
        if (marker_value("hostname", a, sizeof a)) snprintf(opt_hostname, sizeof opt_hostname, "%s", a);
        if (marker_value("swap", a, sizeof a)) opt_swap = atol(a);
        if (marker_value("selfhost", a, sizeof a)) opt_selfhost = atoi(a);
        if (marker_value("firmware", a, sizeof a)) opt_firmware = atoi(a) && medium_has("firmware");
        if (marker_value("default", a, sizeof a)) opt_default = atoi(a);
        if (!valid_login(opt_user) || !valid_hash(root_hash) || !valid_hash(user_hash))
            die("--auto: the marker's user or hashes are not valid");
        if (published_hash(root_hash) || published_hash(user_hash))
            die("--auto: a password of the marker is empty or one of the live image's published ones");
        step("automatic mode: disk %s (marked), user %s", k->name, opt_user);
    } else {
        if (!*opt_disk) {
            printf("Disks:\n");
            print_disks();
            ask("Install onto which disk (its name, e.g. sda)? ", opt_disk, sizeof opt_disk, 1);
        }
        if (!(k = disk_named(opt_disk)))
            die("no disk %s", opt_disk);
        if (why_not(k))
            die("%s cannot be used: %s", k->name, why_not(k));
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
    install(k);
    return 0;
}
