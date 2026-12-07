#!/usr/bin/tcc -run
/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * autarkeia-drives: the disk drives on the desktop, a C script run by tcc (like every script of
 * this system).  /init starts it as root in the background, on the live and the installed
 * system.  Every 2 seconds it looks at the block devices (/sys/class/block):
 *
 *  - a file system it does not know yet (busybox blkid: vfat, exfat, ntfs, ext2/3/4, iso9660)
 *    on a device nothing has mounted (so never the system's own root, ESP or swap, nor the boot
 *    medium) is mounted on /media/<label> (the device's name when it has no label): FAT, exFAT
 *    and NTFS owned by the desktop's user (UID 1000) with "flush", so that writes reach a stick
 *    soon; ISO 9660 read-only; ext2/3/4 with the owners they have.  Only a removable drive (a
 *    USB stick or disk, a memory card: sysfs "removable", or on USB) is mounted for writing;
 *    the partitions of the computer's own disks are mounted read-only (ext3/4 without replaying
 *    their journal), so that another system on them (a Windows that hibernated, a Linux whose
 *    journal is not clean) finds them exactly as it left them;
 *  - each account's ~/Desktop (UID 1000 and up) gets a link <label> -> /media/<label>, which
 *    xfiles shows with its drive icon (/etc/X11/Xresources: ~/Desktop/<any link to a directory> = mount_dir);
 *  - a device that has gone (a stick pulled out) is unmounted (lazily), its /media directory
 *    and its desktop links removed;
 *  - while the hard disk installer runs (its PID in /run/autarkeia-drives.pause), everything
 *    mounted here is unmounted and nothing new is mounted: the installer needs its target disk
 *    free and makes partitions that must not be mounted under it.  Having let go, it writes
 *    that PID to /run/autarkeia-drives.paused, which the installer waits for when the PID in
 *    /run/autarkeia-drives.pid (this program) lives;
 *  - the sound devices (everything in /dev/snd, also a USB headset plugged in later) are made usable by
 *    every account (0666: devtmpfs makes them root-only), so that the desktop's tray
 *    (autarkeia-tray) can show and set the volume; this system has no audio group.
 *
 * Usage: autarkeia-drives [--once]   (--once: one look, then exit; the log on stdout)
 * State: /run/autarkeia-drives (one line per mount: device, mount point).
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <dirent.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/mount.h>
#include <sys/wait.h>

#define MEDIA "/media"
#define STATE "/run/autarkeia-drives"
#define PAUSE "/run/autarkeia-drives.pause"
#define PAUSED "/run/autarkeia-drives.paused"
#define PIDFILE "/run/autarkeia-drives.pid"
#define MAXD 32

struct mnt { char dev[64], dir[160], name[96]; };
static struct mnt mnts[MAXD];
static int nmnts;

static int exists(const char *p) { struct stat st; return lstat(p, &st) == 0; }
static int paused(void);

/* blkid of DEV: TYPE and LABEL ("" when none); 0 when it has a file system */
static int probe(const char *dev, char *type, size_t tl, char *label, size_t ll)
{
    char cmd[128], line[512], *p;
    FILE *f;
    type[0] = label[0] = 0;
    snprintf(cmd, sizeof cmd, "blkid %s 2>/dev/null", dev);
    if (!(f = popen(cmd, "r")))
        return -1;
    if (!fgets(line, sizeof line, f))
        line[0] = 0;
    pclose(f);
    if ((p = strstr(line, " TYPE=\"")))
        snprintf(type, tl, "%.*s", (int)strcspn(p + 7, "\""), p + 7);
    if ((p = strstr(line, " LABEL=\"")))
        snprintf(label, ll, "%.*s", (int)strcspn(p + 8, "\""), p + 8);
    return *type ? 0 : -1;
}

/* is DEV (/dev/NAME), or one of its partitions, mounted by someone else?  By device number
 * (/proc/self/mountinfo's major:minor): the root mounted by the kernel is listed in
 * /proc/mounts as /dev/root, not by its name */
static int mounted(const char *dev)
{
    const char *name = dev + 5;
    char p[300], line[1024], devs[64][16];
    int n = 0, r = 0;
    FILE *f;
    DIR *d;
    struct dirent *e;
    snprintf(p, sizeof p, "/sys/class/block/%s/dev", name);   /* the device itself */
    if ((f = fopen(p, "r"))) {
        if (fgets(devs[n], sizeof devs[n], f))
            devs[n][strcspn(devs[n], "\n")] = 0, n++;
        fclose(f);
    }
    snprintf(p, sizeof p, "/sys/class/block/%s", name);        /* its partitions */
    if ((d = opendir(p))) {
        while ((e = readdir(d)) && n < 64) {
            if (strncmp(e->d_name, name, strlen(name)) || !e->d_name[strlen(name)])
                continue;
            snprintf(p, sizeof p, "/sys/class/block/%s/%s/dev", name, e->d_name);
            if ((f = fopen(p, "r"))) {
                if (fgets(devs[n], sizeof devs[n], f))
                    devs[n][strcspn(devs[n], "\n")] = 0, n++;
                fclose(f);
            }
        }
        closedir(d);
    }
    if (!(f = fopen("/proc/self/mountinfo", "r")))
        return 0;
    while (fgets(line, sizeof line, f) && !r) {
        char mm[16];
        if (sscanf(line, "%*s %*s %15s", mm) != 1)
            continue;
        for (int i = 0; i < n; i++)
            if (!strcmp(mm, devs[i]))
                r = 1;
    }
    fclose(f);
    return r;
}

static int ours(const char *dev)
{
    for (int i = 0; i < nmnts; i++)
        if (!strcmp(mnts[i].dev, dev))
            return 1;
    return 0;
}

/* a directory name from a label: no '/', no leading '.', not empty */
static void clean_name(const char *in, char *out, size_t len)
{
    size_t j = 0;
    for (size_t i = 0; in[i] && j + 1 < len; i++) {
        char c = in[i];
        if (c == '/' || c == ':' || (unsigned char)c < ' ')
            c = '_';
        if (j == 0 && c == '.')
            c = '_';
        out[j++] = c;
    }
    out[j] = 0;
}

/* the accounts with a desktop: UID >= 1000 from /etc/passwd, their ~/Desktop */
static void each_desktop(void (*fn)(const char *desktop, uid_t uid, gid_t gid, void *arg), void *arg)
{
    FILE *f = fopen("/etc/passwd", "r");
    char line[512];
    if (!f)
        return;
    while (fgets(line, sizeof line, f)) {
        char *fld[7], *s = line;
        int n = 0;
        while (n < 7 && (fld[n] = strsep(&s, ":")))
            n++;
        if (n < 6 || atoi(fld[2]) < 1000)
            continue;
        char d[300];
        struct stat st;
        snprintf(d, sizeof d, "%s/Desktop", fld[5]);
        if (stat(d, &st) == 0 && S_ISDIR(st.st_mode))
            fn(d, atoi(fld[2]), atoi(fld[3]), arg);
    }
    fclose(f);
}

static void add_link(const char *desktop, uid_t uid, gid_t gid, void *arg)
{
    struct mnt *m = arg;
    char l[400];
    snprintf(l, sizeof l, "%s/%s", desktop, m->name);
    if (exists(l))
        return;
    if (symlink(m->dir, l) == 0)
        lchown(l, uid, gid);
}

static void del_link(const char *desktop, uid_t uid, gid_t gid, void *arg)
{
    struct mnt *m = arg;
    char l[400], t[300];
    ssize_t n;
    (void)uid; (void)gid;
    snprintf(l, sizeof l, "%s/%s", desktop, m->name);
    if ((n = readlink(l, t, sizeof t - 1)) > 0) {
        t[n] = 0;
        if (!strcmp(t, m->dir))         /* only our own link */
            unlink(l);
    }
}

static void save_state(void)
{
    FILE *f = fopen(STATE, "w");
    if (!f)
        return;
    for (int i = 0; i < nmnts; i++)
        fprintf(f, "%s %s\n", mnts[i].dev, mnts[i].dir);
    fclose(f);
}

/* a removable drive: the disk of NAME (a partition's parent) says "removable", or sits on USB
 * (a USB hard disk says removable 0) or on an MMC/SD host */
static int removable(const char *name)
{
    char p[300], t[512], v[8] = "";
    ssize_t n;
    FILE *f;
    snprintf(p, sizeof p, "/sys/class/block/%s", name);
    if ((n = readlink(p, t, sizeof t - 1)) <= 0)
        return 0;
    t[n] = 0;
    if (strstr(t, "/usb") || strstr(t, "/mmc"))
        return 1;
    snprintf(p, sizeof p, "/sys/class/block/%s/partition", name);
    if (exists(p))                       /* the parent's "removable" */
        snprintf(p, sizeof p, "/sys/class/block/%s/../removable", name);
    else
        snprintf(p, sizeof p, "/sys/class/block/%s/removable", name);
    if ((f = fopen(p, "r"))) {
        if (!fgets(v, sizeof v, f))
            v[0] = 0;
        fclose(f);
    }
    return v[0] == '1';
}

static void try_mount(const char *name)
{
    char dev[64], type[32], label[96], base[96], dir[160], opts[96] = "";
    unsigned long flags = MS_NOSUID | MS_NODEV;
    const char *fstype;
    struct mnt *m;
    snprintf(dev, sizeof dev, "/dev/%s", name);
    if (nmnts >= MAXD || ours(dev) || mounted(dev) || probe(dev, type, sizeof type, label, sizeof label))
        return;
    if (!strcmp(type, "vfat"))
        fstype = "vfat", snprintf(opts, sizeof opts, "uid=1000,gid=1000,umask=022,flush,utf8");
    else if (!strcmp(type, "exfat"))
        fstype = "exfat", snprintf(opts, sizeof opts, "uid=1000,gid=1000,umask=022");
    else if (!strcmp(type, "ntfs"))
        fstype = "ntfs3", snprintf(opts, sizeof opts, "uid=1000,gid=1000,umask=022");
    else if (!strcmp(type, "ext2") || !strcmp(type, "ext3") || !strcmp(type, "ext4"))
        fstype = type;
    else if (!strcmp(type, "iso9660"))
        fstype = "iso9660", flags |= MS_RDONLY;
    else
        return;                         /* swap, an unknown or unsupported file system */
    if (!removable(name)) {             /* the computer's own disk: read-only (see the top) */
        flags |= MS_RDONLY;
        if (!strcmp(type, "ext3") || !strcmp(type, "ext4"))
            snprintf(opts, sizeof opts, "noload");
    }
    if (paused())                       /* the installer started during this scan */
        return;
    clean_name(*label ? label : name, base, sizeof base);
    snprintf(dir, sizeof dir, MEDIA "/%s", base);
    for (int k = 2; exists(dir) && k < 100; k++)    /* two sticks with the same label */
        snprintf(dir, sizeof dir, MEDIA "/%s-%d", base, k);
    mkdir(MEDIA, 0755);
    if (mkdir(dir, 0755) < 0 && errno != EEXIST)
        return;
    if (mount(dev, dir, fstype, flags, *opts ? opts : NULL) < 0) {
        printf("autarkeia-drives: %s (%s): cannot mount: %s\n", dev, type, strerror(errno));
        rmdir(dir);
        return;
    }
    m = &mnts[nmnts++];
    snprintf(m->dev, sizeof m->dev, "%s", dev);
    snprintf(m->dir, sizeof m->dir, "%s", dir);
    snprintf(m->name, sizeof m->name, "%s", strrchr(dir, '/') + 1);
    each_desktop(add_link, m);
    printf("autarkeia-drives: %s (%s%s%s) on %s%s\n", dev, type, *label ? ", " : "", label, dir,
           flags & MS_RDONLY ? ", read-only" : "");
    save_state();
}

/* every device of /sys/class/block that may carry a file system: a partition, or a whole disk
 * without partitions (a stick formatted without a table, a CD); not loop, ram, zram devices */
static void scan(void)
{
    DIR *d = opendir("/sys/class/block");
    struct dirent *e;
    char p[300], v[32];
    if (!d)
        return;
    while ((e = readdir(d))) {
        const char *n = e->d_name;
        if (n[0] == '.' || !strncmp(n, "loop", 4) || !strncmp(n, "ram", 3) || !strncmp(n, "zram", 4))
            continue;
        snprintf(p, sizeof p, "/sys/class/block/%s/size", n);
        FILE *f = fopen(p, "r");
        if (!f || !fgets(v, sizeof v, f) || atoll(v) == 0) {
            if (f)
                fclose(f);
            continue;
        }
        fclose(f);
        snprintf(p, sizeof p, "/sys/class/block/%s/partition", n);
        if (!exists(p)) {               /* a whole disk: only when it has no partitions */
            DIR *sd;
            struct dirent *se;
            int parts = 0;
            snprintf(p, sizeof p, "/sys/class/block/%s", n);
            if ((sd = opendir(p))) {
                while ((se = readdir(sd)))
                    if (!strncmp(se->d_name, n, strlen(n)))
                        parts = 1;
                closedir(sd);
            }
            if (parts)
                continue;
        }
        try_mount(n);
    }
    closedir(d);
}

/* the installer is running: the process its pause file names lives */
static int pause_pid;
static int paused(void)
{
    FILE *f = fopen(PAUSE, "r");
    int pid = 0;
    if (!f)
        return 0;
    if (fscanf(f, "%d", &pid) != 1)
        pid = 0;
    fclose(f);
    if (pid > 0 && (kill(pid, 0) == 0 || errno == EPERM)) {
        pause_pid = pid;
        return 1;
    }
    unlink(PAUSE);                      /* left behind by an installer that was killed */
    return 0;
}

/* our mounts whose device has gone (all of them with ALL): unmounted, cleaned up */
static void reap(int all)
{
    for (int i = 0; i < nmnts; i++) {
        char p[300];
        snprintf(p, sizeof p, "/sys/class/block/%s", mnts[i].dev + 5);
        if (!all && exists(p))
            continue;
        umount2(mnts[i].dir, MNT_DETACH);
        rmdir(mnts[i].dir);
        each_desktop(del_link, &mnts[i]);
        printf("autarkeia-drives: %s %s, %s unmounted\n", mnts[i].dev, all ? "released for the installer" : "gone", mnts[i].dir);
        mnts[i] = mnts[--nmnts];
        i--;
        save_state();
    }
}

/* the sound devices for everyone (see the top) */
static void sound_perms(void)
{
    DIR *d = opendir("/dev/snd");
    struct dirent *e;
    char p[300];
    struct stat st;
    if (!d)
        return;
    while ((e = readdir(d))) {
        snprintf(p, sizeof p, "/dev/snd/%s", e->d_name);
        if (e->d_name[0] != '.' && stat(p, &st) == 0 && S_ISCHR(st.st_mode) && (st.st_mode & 0777) != 0666)
            chmod(p, 0666);
    }
    closedir(d);
}

int main(int argc, char **argv)
{
    int acked = 0, once = argc > 1 && !strcmp(argv[1], "--once");
    if (getuid() != 0) {
        fprintf(stderr, "autarkeia-drives: needs root (it mounts the drives)\n");
        return 1;
    }
    setvbuf(stdout, NULL, _IOLBF, 0);
    signal(SIGPIPE, SIG_IGN);
    if (!once) {
        FILE *f = fopen(PIDFILE, "w");
        if (f) {
            fprintf(f, "%d\n", (int)getpid());
            fclose(f);
        }
    }
    for (;;) {
        if (paused()) {
            reap(1);
            if (!acked) {                   /* tell the installer the disks are free */
                FILE *f = fopen(PAUSED, "w");
                if (f) {
                    fprintf(f, "%d\n", pause_pid);
                    fclose(f);
                }
                acked = 1;
            }
            if (once)
                return 0;
            sleep(1);
            continue;
        }
        if (acked) {
            unlink(PAUSED);
            acked = 0;
        }
        reap(0);
        scan();
        for (int i = 0; i < nmnts; i++)  /* a desktop made after the mount (xfiles -d makes it) */
            each_desktop(add_link, &mnts[i]);
        sound_perms();
        if (once)
            return 0;
        sleep(2);
    }
}
