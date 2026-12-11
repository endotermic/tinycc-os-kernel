#!/usr/bin/tcc -run
/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * /init of the busybox image (userland/initramfs.list): a C script.  The kernel runs it
 * through the "#!" line: /usr/bin/tcc (the guest's static musl tcc) compiles it in memory
 * and runs main() (-run), so PID 1 is tcc running this program.  Every script of this
 * system is C run this way; there are no shell scripts in the image.
 *
 * It mounts the API filesystems (only /bin/busybox and /bin/sh exist in the cpio, so the
 * applets are called through busybox until --install has made the links), mounts the boot
 * medium for its firmware files (firmware-medium, booted from the ISO only), brings the
 * network up (DHCP on every Ethernet interface, udhcpc with the C script
 * /usr/share/udhcpc/default.script), prints the banner with the devices found, keeps a
 * getty on tty2-tty4, then runs an interactive shell on PID 1's console as the unprivileged
 * user (login -f user; su gives root).  The shell is a child, not
 * an exec: PID 1 exiting would panic the kernel.  When the shell ends ('exit' or Ctrl-D)
 * we reboot, and QEMU (-no-reboot) exits.
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <sys/mount.h>
#include <sys/reboot.h>
#include <sys/stat.h>
#include <sys/statfs.h>
#include <sys/swap.h>
#include <sys/sysmacros.h>
#include <sys/utsname.h>
#include <pwd.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <dirent.h>
#include <termios.h>
#include <time.h>

/* the account the consoles log in as (login -f: no password asked); the gettys and xdm
 * ask the passwords of /etc/shadow.  An installed system (below) has no such account: its
 * consoles ask for a login, and tcc.startx runs as the user of the installation (UID 1000) */
#define CONSOLE_USER "ada"

/* Installed on a disk (docs/INSTALLER.md, stage 3): the root is the ext4 file system the
 * kernel mounted read-only (root=PARTUUID=... ro), not the RAM file system of the live image.
 * Then /init checks it (e2fsck -p), remounts it read-write, mounts /etc/fstab's file systems
 * and tmpfs on /tmp and /run, and at shutdown remounts it read-only again. */
static int installed;
static char root_dev[64], root_partuuid[64];
static const char *console_user(void);

static int exists(const char *p) { struct stat st; return stat(p, &st) == 0; }
static int is_exec(const char *p) { struct stat st; return stat(p, &st) == 0 && S_ISREG(st.st_mode) && access(p, X_OK) == 0; }

/* the whole file, NUL-terminated (NULL if it cannot be read); *lenp gets its size */
static char *read_file(const char *path, size_t *lenp)
{
    FILE *f = fopen(path, "r");
    size_t cap = 4096, len = 0, n;
    char *buf;
    if (!f)
        return NULL;
    buf = malloc(cap);
    while (buf && (n = fread(buf + len, 1, cap - len - 1, f)) > 0) {
        len += n;
        if (cap - len < 1024)
            buf = realloc(buf, cap *= 2);
    }
    fclose(f);
    if (!buf)
        return NULL;
    buf[len] = 0;
    if (lenp)
        *lenp = len;
    return buf;
}

/* the first line of a file, without the newline ("" if unreadable) */
static char *first_line(const char *path)
{
    char *s = read_file(path, NULL), *nl;
    if (!s)
        return strdup("");
    if ((nl = strchr(s, '\n')))
        *nl = 0;
    return s;
}

/* run a command (PATH search), wait for it; its exit status, 127 if it cannot be run */
static int run(char *const argv[])
{
    pid_t pid;
    int st;
    fflush(NULL);
    pid = fork();
    if (pid < 0)
        return 127;
    if (pid == 0) {
        execvp(argv[0], argv);
        fprintf(stderr, "init: cannot run %s: %s\n", argv[0], strerror(errno));
        _exit(127);
    }
    while (waitpid(pid, &st, 0) < 0)
        if (errno != EINTR)
            return 127;
    return WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st);
}

static int runl(const char *arg0, ...)
{
    char *argv[16];
    int n = 0;
    va_list ap;
    argv[n++] = (char *)arg0;
    va_start(ap, arg0);
    while (n < 15 && (argv[n] = va_arg(ap, char *)))
        n++;
    va_end(ap);
    argv[n] = NULL;
    return run(argv);
}

/* the first line of a command's output ("" if it cannot be run) */
static char *capture_line(char *const argv[])
{
    int fds[2], st;
    pid_t pid;
    char buf[512], *nl;
    ssize_t n, len = 0;
    if (pipe(fds) < 0)
        return strdup("");
    fflush(NULL);
    pid = fork();
    if (pid < 0)
        return strdup("");
    if (pid == 0) {
        int null = open("/dev/null", O_WRONLY);
        dup2(fds[1], 1);
        if (null >= 0)
            dup2(null, 2);
        close(fds[0]);
        close(fds[1]);
        execvp(argv[0], argv);
        _exit(127);
    }
    close(fds[1]);
    while (len < (ssize_t)sizeof buf - 1 && (n = read(fds[0], buf + len, sizeof buf - 1 - len)) > 0)
        len += n;
    close(fds[0]);
    while (waitpid(pid, &st, 0) < 0 && errno == EINTR)
        ;
    buf[len] = 0;
    if ((nl = strchr(buf, '\n')))
        *nl = 0;
    return strdup(buf);
}

/* the entries of a directory that start with prefix (every entry with NULL), sorted, as
 * "a b c" in a static buffer; their number is returned */
static int list_dir(const char *dir, const char *prefix, char *out, size_t len)
{
    DIR *d = opendir(dir);
    struct dirent *e;
    char *names[64];
    int n = 0, i, j;
    out[0] = 0;
    if (!d)
        return 0;
    while ((e = readdir(d)) && n < 64)
        if (e->d_name[0] != '.' && (!prefix || strncmp(e->d_name, prefix, strlen(prefix)) == 0))
            names[n++] = strdup(e->d_name);
    closedir(d);
    for (i = 1; i < n; i++)   /* insertion sort: eth0 before eth1, input0 before input10 */
        for (j = i; j > 0 && strcmp(names[j - 1], names[j]) > 0; j--) {
            char *t = names[j]; names[j] = names[j - 1]; names[j - 1] = t;
        }
    for (i = 0; i < n; i++) {
        if (strlen(out) + strlen(names[i]) + 2 < len) {
            if (out[0])
                strcat(out, " ");
            strcat(out, names[i]);
        }
        free(names[i]);
    }
    return n;
}

/* the driver bound to a sysfs device, "" if none */
static const char *driver_of(const char *devpath)
{
    static char link[256];
    char path[300];
    ssize_t n;
    snprintf(path, sizeof path, "%s/driver", devpath);
    n = readlink(path, link, sizeof link - 1);
    if (n <= 0)
        return "";
    link[n] = 0;
    return strrchr(link, '/') ? strrchr(link, '/') + 1 : link;
}

/* the IPv4 address of an interface, "" if it has none */
static const char *ipv4_of(const char *ifname)
{
    static char addr[32];
    struct ifreq ifr;
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    addr[0] = 0;
    memset(&ifr, 0, sizeof ifr);
    snprintf(ifr.ifr_name, sizeof ifr.ifr_name, "%s", ifname);
    if (fd >= 0 && ioctl(fd, SIOCGIFADDR, &ifr) == 0)
        inet_ntop(AF_INET, &((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr, addr, sizeof addr);
    if (fd >= 0)
        close(fd);
    return addr;
}

/* The network: the loopback up, DHCP on every Ethernet interface (udhcpc keeps running in
 * the background for the renewals; without an answer it gives up after three tries and
 * retries in the background).  QEMU's user-mode network answers at once. */
static void network_up(void)
{
    char names[256], *name, *save;
    runl("ifconfig", "lo", "up", NULL);
    list_dir("/sys/class/net", "eth", names, sizeof names);
    for (name = strtok_r(names, " ", &save); name; name = strtok_r(NULL, " ", &save)) {
        /* up first: udhcpc's own deconfig step does it through the script, but a
         * script failure must not leave it looping on a downed interface */
        runl("ifconfig", name, "up", NULL);
        runl("udhcpc", "-i", name, "-b", "-t", "3", "-T", "1", NULL);
    }
}

/* the devices found, for the banner: one line for the network, one for the rest */
static void device_lines(FILE *out)
{
    char names[256], path[300], line[512], *name, *save, *s, *p;
    int n;
    /* network: eth0 10.0.2.15 (e1000), wlan0 wlan1 (mac80211_hwsim); bluetooth: hci0 */
    line[0] = 0;
    list_dir("/sys/class/net", NULL, names, sizeof names);
    for (name = strtok_r(names, " ", &save); name; name = strtok_r(NULL, " ", &save)) {
        const char *ip, *drv;
        if (strcmp(name, "lo") == 0 || strncmp(name, "hwsim", 5) == 0)
            continue;
        snprintf(path, sizeof path, "/sys/class/net/%s/device", name);
        drv = driver_of(path);
        ip = ipv4_of(name);
        snprintf(path, sizeof path, "%s%s%s%s%s%s%s", line[0] ? ", " : "", name, *ip ? " " : "", ip,
                 *drv ? " (" : "", drv, *drv ? ")" : "");
        if (strlen(line) + strlen(path) < sizeof line)
            strcat(line, path);
    }
    if (line[0] || exists("/sys/class/bluetooth")) {
        fprintf(out, "*** network: %s", line[0] ? line : "no interface");
        if (exists("/sys/class/bluetooth")) {
            n = list_dir("/sys/class/bluetooth", "hci", names, sizeof names);
            fprintf(out, "; bluetooth: %s", n ? names : "no controller (btusb, hci_uart, vhci)");
        }
        fprintf(out, "\n");
    }
    /* sound: HDA Intel (/dev/dsp); usb: 2 devices: ...; mouse: /dev/input/mice (name) */
    line[0] = 0;
    s = first_line("/proc/asound/cards");
    if (exists("/proc/asound/cards")) {
        if ((p = strchr(s, ':'))) {
            while (*++p == ' ')
                ;
            snprintf(line, sizeof line, "sound: %s%s", p, exists("/dev/dsp") ? " (/dev/dsp)" : "");
        } else
            snprintf(line, sizeof line, "sound: no card");
    }
    free(s);
    if (exists("/sys/bus/usb/devices")) {
        char list[256] = "";
        n = 0;
        list_dir("/sys/bus/usb/devices", NULL, names, sizeof names);
        for (name = strtok_r(names, " ", &save); name; name = strtok_r(NULL, " ", &save)) {
            if (strchr(name, ':') || strncmp(name, "usb", 3) == 0)
                continue;   /* interfaces and root hubs */
            snprintf(path, sizeof path, "/sys/bus/usb/devices/%s/product", name);
            s = first_line(path);
            n++;
            if (strlen(list) + strlen(s) + 3 < sizeof list) {
                if (list[0])
                    strcat(list, "; ");
                strcat(list, s);
            }
            free(s);
        }
        snprintf(path, sizeof path, "%susb: %d device%s%s%s", line[0] ? "; " : "", n, n == 1 ? "" : "s",
                 n ? ": " : "", list);
        if (strlen(line) + strlen(path) < sizeof line)
            strcat(line, path);
    }
    if (exists("/dev/input/mice")) {
        char mice[128] = "";
        list_dir("/sys/class/input", "mouse", names, sizeof names);
        for (name = strtok_r(names, " ", &save); name; name = strtok_r(NULL, " ", &save)) {
            snprintf(path, sizeof path, "/sys/class/input/%s/device/name", name);
            s = first_line(path);
            if (strlen(mice) + strlen(s) + 3 < sizeof mice) {
                if (mice[0])
                    strcat(mice, "; ");
                strcat(mice, s);
            }
            free(s);
        }
        snprintf(path, sizeof path, "%smouse: /dev/input/mice%s%s%s", line[0] ? "; " : "", mice[0] ? " (" : "",
                 mice, mice[0] ? ")" : "");
        if (strlen(line) + strlen(path) < sizeof line)
            strcat(line, path);
    }
    if (line[0])
        fprintf(out, "*** %s\n", line);
    if (is_exec("/usr/bin/devices-test"))
        fprintf(out, "*** devices-test checks every device (network, Wi-Fi, Bluetooth, sound, USB, mouse, screen)\n");
}

/* the value of "key:" in /proc/meminfo, in MB */
static long meminfo_mb(const char *key)
{
    char *s = read_file("/proc/meminfo", NULL), *p;
    long kb = 0;
    if (s && (p = strstr(s, key)) && (p == s || p[-1] == '\n'))
        kb = atol(p + strlen(key));
    free(s);
    return kb / 1024;
}

static void banner(FILE *out)
{
    struct utsname u;
    char *s, *p, *bb_build;
    size_t len;
    uname(&u);
    /* Which busybox is this?  tcc names its read-only data section .data.ro (the name stays in
     * the stripped binary); a static glibc carries its tunables' names. */
    if ((s = read_file("/bin/busybox", &len)) && memmem(s, len, ".data.ro", 8))
        bb_build = "static, musl -- compiled and linked by tinycc as well";
    else if (s && memmem(s, len, "GLIBC_TUNABLES", 14))
        bb_build = "static, glibc -- the gcc reference build, not tinycc";
    else
        bb_build = "static, unknown toolchain";
    free(s);
    fprintf(out, "\n*** Autarkeia OS: %s %s %s, %s\n", u.sysname, u.release, u.machine, u.version);
    /* the release, from /etc/os-release's PRETTY_NAME */
    {
        char *rel = read_file("/etc/os-release", &len), *q, *e;
        if (rel && (q = strstr(rel, "PRETTY_NAME=\"")) && (e = strchr(q + 13, '"'))) {
            *e = 0;
            fprintf(out, "*** release: %s\n", q + 13);
        }
        free(rel);
    }
    fprintf(out, "*** every file of this kernel was compiled, assembled and linked by tinycc (tcc, tld)\n");
    /* "BusyBox v1.38.0 (date) multi-call binary." -> the first two words */
    s = capture_line((char *[]){ "/bin/busybox", NULL });
    if ((p = strchr(s, ' ')) && (p = strchr(p + 1, ' ')))
        *p = 0;
    fprintf(out, "*** %s (%s)\n", s, bb_build);
    free(s);
    if (is_exec("/usr/bin/tcc")) {
        s = capture_line((char *[]){ "tcc", "-v", NULL });
        fprintf(out, "*** %s is installed, static, musl libc:  try  tcc -run hello.c\n", s);
        free(s);
    }
    if (is_exec("/usr/bin/nnn"))
        fprintf(out, "*** file manager: nnn (? lists its keys, q quits, Enter opens a file in vi)\n");
    /* links: text mode, TLS from the tcc-built LibreSSL (certificates verified against
     * /etc/ssl/cert.pem); the host is 10.0.2.2 on the user-mode network (python3 -m
     * http.server there serves a directory) */
    if (is_exec("/usr/bin/links"))
        fprintf(out, "*** web browser: links (text mode, http and https: links https://linux.org/ or http://10.0.2.2:8000/; Esc opens the menu, q quits; links -dump URL prints a page)\n");
    /* the graphical mode: TinyX's Xfbdev on the framebuffer, the JWM window manager (when
     * the image has it) and links -g on it (startx, userland/startx.c); the server takes a
     * free virtual terminal and switches the screen to it, back when the session ends */
    if (is_exec("/usr/bin/Xfbdev") && exists("/dev/fb0")) {
        if (is_exec("/usr/bin/jwm"))
            fprintf(out, "*** graphical mode: startx [URL] (the X server Xfbdev on the framebuffer, the JWM window manager and its desktop, links -g only for a URL; Log out in JWM's menu, on the desktop or Alt-F1, ends it%s%s%s%s)\n",
                    is_exec("/usr/bin/mlterm") ? "; Terminal in that menu or Ctrl-Alt-T opens mlterm" : "",
                    is_exec("/usr/bin/xfiles") ? "; File manager there or Ctrl-Alt-F opens xfiles" : "",
                    is_exec("/usr/bin/xedit") ? "; Text editor there or Ctrl-Alt-E opens xedit" : "",
                    is_exec("/usr/bin/netsurf") ? "; Web browser (NetSurf) there opens NetSurf, with CSS layout and JavaScript: netsurf [URL]" : "");
        else
            fprintf(out, "*** graphical mode: startx [URL] (the X server Xfbdev on the framebuffer, links -g on it; q in links ends it)\n");
    }
    /* the build number counts the generations: #1 was built on the host (scripts/build.sh),
     * #2 inside a guest running #1, and so on (userland/selfhost/build-kernel sets
     * KBUILD_BUILD_VERSION and KBUILD_BUILD_HOST=tinycc-os-guest) */
    s = first_line("/proc/version");
    if ((p = strchr(s, '('))) {
        char *e = strchr(++p, ')');
        if (e)
            *e = 0;
        if ((e = strrchr(p, '@')) && strcmp(e, "@tinycc-os-guest") == 0) {
            char gen[16] = "?";
            if (u.version[0] == '#')
                snprintf(gen, sizeof gen, "%ld", strtol(u.version + 1, NULL, 10));
            fprintf(out, "*** generation %s: this kernel was built inside an Autarkeia OS guest (%s), with the guest's own tcc, tld and make\n", gen, p);
        }
    }
    free(s);
    if (is_exec("/usr/bin/build-kernel")) {
        fprintf(out, "*** self-hosting: build-kernel rebuilds this kernel from /usr/src, build-toolchain rebuilds tcc and tld,\n");
        fprintf(out, "***   send-file copies results to the host; %ld CPUs, %ld MB RAM; see /usr/share/tinycc-os-kernel/README\n",
                sysconf(_SC_NPROCESSORS_ONLN), meminfo_mb("MemTotal:"));
    }
    if (exists("/sys/class/graphics/fb0")) {
        char *size = first_line("/sys/class/graphics/fb0/virtual_size"), *name = first_line("/sys/class/graphics/fb0/name");
        if ((p = strchr(size, ',')))
            *p = 'x';
        fprintf(out, "*** screen: framebuffer %s (%s), tty1-tty6; logins on tty2-tty4 (Alt-F2..F4)\n", size, name);
        free(size);
        free(name);
    } else if (exists("/dev/tty1")) {
        fprintf(out, "*** screen: VGA text console, tty1-tty6; logins on tty2-tty4 (Alt-F2..F4)\n");
    }
    device_lines(out);
    if (installed) {
        char *inst = read_file("/etc/autarkeia-installed", NULL), *d = inst ? strstr(inst, "date=") : NULL;
        if (d)
            d[strcspn(d, "\n")] = 0;
        fprintf(out, "*** installed on %s (PARTUUID %s, ext4)%s%s; /etc/fstab mounted, /tmp and /run in RAM\n",
                root_dev, *root_partuuid ? root_partuuid : "?", d ? ", " : "", d ? d + 5 : "");
        free(inst);
        fprintf(out, "*** accounts: root and %s, with the passwords set at installation; su gives root\n", console_user());
        if (is_exec("/usr/bin/xdm"))
            fprintf(out, "*** graphical login: xdm (GRUB's default entry): the session is %s\n",
                    is_exec("/usr/bin/jwm") ? "JWM and its desktop (Log out in JWM's menu returns to the greeter)" : "links -g");
        fprintf(out, "*** poweroff or reboot (as root, or JWM's menu) ends the machine; the root is remounted read-only first\n\n");
    } else {
        fprintf(out, "*** accounts: ada (lovelace), grace (hopper), dennis (ritchie); root has no password.  This shell is ada's; su gives root: builds, mounts and the self-hosting commands need it\n");
        if (is_exec("/usr/bin/xdm"))
            fprintf(out, "*** graphical login: xdm (the ISO's default; tcc.xdm on the command line, run.sh --xdm): the greeter lists the accounts, the session is %s\n",
                    is_exec("/usr/bin/jwm") ? "JWM and its desktop (Log out in JWM's menu returns to the greeter)" : "links -g");
        fprintf(out, "*** 'exit' (or Ctrl-D) in the console's shell shuts the machine down\n\n");
    }
    fflush(out);
}

/* a session of its own with the given tty as its controlling terminal, running the command */
static pid_t spawn_on_tty(const char *tty, char *const argv[], int with_banner)
{
    pid_t pid;
    fflush(NULL);
    pid = fork();
    if (pid != 0)
        return pid;
    setsid();
    if (tty) {
        /* the session leader opens the tty itself, which makes it its controlling terminal */
        int fd = open(tty, O_RDWR);
        if (fd < 0)
            _exit(1);
        dup2(fd, 0);
        dup2(fd, 1);
        dup2(fd, 2);
        if (fd > 2)
            close(fd);
    }
    if (with_banner)
        banner(stdout);
    execvp(argv[0], argv);
    _exit(127);
    return -1;
}

/* The logins on the other virtual terminals, tty2-tty4 (Alt-F2 to Alt-F4 on the screen):
 * a getty on each, which runs login (/etc/passwd: root, no password) and then the shell;
 * when the session ends, a new getty.  tty1 keeps the shell with the banner, the X server
 * (startx) takes the next free terminal after these. */
#define NGETTY 5
/* getty's login program: login -p (userland/getty-login.c), so that a login keeps the PATH set
 * below, with the sbin directories: poweroff, reboot and halt are every user's commands */
#define GETTY_LOGIN "/usr/sbin/getty-login"
/* the fourth: tty1 on an installed system (its console shell is a login prompt there) */
/* the fifth: the serial port on an installed system when it is a console but not the primary
 * one (GRUB's graphical entries: console=ttyS0 console=tty0), so a headless machine has a login */
static struct { const char *tty; pid_t pid; time_t started; } gettys[NGETTY] = { { "tty2" }, { "tty3" }, { "tty4" }, { NULL }, { NULL } };

static void spawn_getty(int i)
{
    char dev[32];
    snprintf(dev, sizeof dev, "/dev/%s", gettys[i].tty ? gettys[i].tty : "");
    gettys[i].pid = -1;
    if (!gettys[i].tty || !exists(dev))
        return;
    gettys[i].started = time(NULL);
    /* getty opens the terminal itself and makes it the controlling terminal of its new
     * session (spawn_on_tty's setsid); "linux" is the TERM it gives login (which keeps it and
     * the rest of this environment: GETTY_LOGIN) */
    gettys[i].pid = strncmp(gettys[i].tty, "ttyS", 4)
        ? spawn_on_tty(NULL, (char *[]){ "getty", "-l", GETTY_LOGIN, "38400", (char *)gettys[i].tty, "linux", NULL }, 0)
        : spawn_on_tty(NULL, (char *[]){ "getty", "-l", GETTY_LOGIN, "-L", "115200", (char *)gettys[i].tty, "xterm-256color", NULL }, 0);
}

static void start_gettys(void)
{
    int i;
    for (i = 0; i < NGETTY; i++)
        spawn_getty(i);
}

/* a child of PID 1 ended: a getty's session gets a new getty (after a second when the last
 * one ended at once, so that a terminal that cannot be opened does not make init spin) */
static void reaped(pid_t pid)
{
    int i;
    for (i = 0; i < NGETTY; i++)
        if (gettys[i].pid == pid) {
            if (time(NULL) - gettys[i].started < 2)
                sleep(1);
            spawn_getty(i);
        }
}

static void wait_for(pid_t pid)
{
    int st;
    pid_t p;
    /* PID 1 reaps every orphan that ends meanwhile as well */
    while ((p = waitpid(-1, &st, 0)) != pid) {
        if (p < 0) {
            if (errno != EINTR)
                break;
            continue;
        }
        reaped(p);
    }
}

/* the value of KEY= in a sysfs uevent file, into out ("" when it is not there) */
static void uevent_value(const char *file, const char *key, char *out, size_t len)
{
    char *s = read_file(file, NULL), *p;
    size_t k = strlen(key);
    out[0] = 0;
    for (p = s; p && *p; ) {
        char *e = strchr(p, '\n');
        if (e)
            *e = 0;
        if (strncmp(p, key, k) == 0 && p[k] == '=')
            snprintf(out, len, "%s", p + k + 1);
        p = e ? e + 1 : NULL;
    }
    free(s);
}

/* the device node of the partition with this PARTUUID (/sys/class/block/<p>/uevent), 0 if found */
static int partuuid_dev(const char *uuid, char *out, size_t len)
{
    DIR *d = opendir("/sys/class/block");
    struct dirent *e;
    char f[300], v[64];
    if (!d)
        return -1;
    while ((e = readdir(d))) {
        if (e->d_name[0] == '.')
            continue;
        snprintf(f, sizeof f, "/sys/class/block/%s/uevent", e->d_name);
        uevent_value(f, "PARTUUID", v, sizeof v);
        if (*v && strcasecmp(v, uuid) == 0) {
            snprintf(out, len, "/dev/%s", e->d_name);
            closedir(d);
            return 0;
        }
    }
    closedir(d);
    return -1;
}

/* a shell on the console for a root that needs repairs by hand, then a reboot */
static void repair_shell(const char *why)
{
    printf("\n*** %s\n*** the root file system %s is still read-only: run  e2fsck %s  by hand, then exit to reboot\n\n",
           why, root_dev, root_dev);
    runl("/bin/busybox", "cttyhack", "/bin/busybox", "sh", NULL);
    sync();
    reboot(RB_AUTOBOOT);
}

/* the installed system's start: the root checked (still read-only) and remounted read-write,
 * tmpfs on /tmp and /run, the host name, /etc/fstab's file systems and swap */
static void disk_root_up(void)
{
    struct stat st;
    char f[96], line[512];
    FILE *fs;
    int rc;
    /* the root's device: its number, then sysfs for the name and the PARTUUID */
    if (stat("/", &st) == 0) {
        char name[48];
        snprintf(f, sizeof f, "/sys/dev/block/%u:%u/uevent", major(st.st_dev), minor(st.st_dev));
        uevent_value(f, "DEVNAME", name, sizeof name);
        uevent_value(f, "PARTUUID", root_partuuid, sizeof root_partuuid);
        if (*name)
            snprintf(root_dev, sizeof root_dev, "/dev/%s", name);
    }
    if (!*root_dev)
        repair_shell("cannot find the root file system's device");
    /* e2fsck -p: 0 clean, 1 errors corrected, 2 corrected and the system should be rebooted
     * (the kernel's view of the mounted root is stale), 4 and more: left uncorrected */
    rc = runl("/usr/sbin/e2fsck", "-p", root_dev, NULL);
    if (rc & 2) {
        printf("*** e2fsck repaired the root file system %s: rebooting\n", root_dev);
        fflush(NULL);
        sync();
        reboot(RB_AUTOBOOT);
    }
    if (rc >= 4)
        repair_shell(rc == 127 ? "no /usr/sbin/e2fsck to check the root file system" : "e2fsck found errors on the root file system it could not correct");
    if (mount("", "/", "", MS_REMOUNT, NULL) < 0)
        repair_shell("cannot remount the root file system read-write");
    mkdir("/tmp", 01777);
    mount("tmpfs", "/tmp", "tmpfs", MS_NOSUID | MS_NODEV, "mode=1777");
    mkdir("/run", 0755);
    mount("tmpfs", "/run", "tmpfs", MS_NOSUID | MS_NODEV, "mode=0755");
    if ((fs = fopen("/etc/hostname", "r"))) {
        if (fgets(line, sizeof line, fs)) {
            line[strcspn(line, "\r\n")] = 0;
            if (*line)
                sethostname(line, strlen(line));
        }
        fclose(fs);
    }
    /* /etc/fstab: PARTUUID= (or a device path) DIR TYPE OPTIONS; the root is mounted already */
    if ((fs = fopen("/etc/fstab", "r"))) {
        while (fgets(line, sizeof line, fs)) {
            char spec[128], dir[128], type[32], opts[128], dev[64];
            if (line[0] == '#' || sscanf(line, "%127s %127s %31s %127s", spec, dir, type, opts) != 4)
                continue;
            if (strcmp(dir, "/") == 0)
                continue;
            if (strncmp(spec, "PARTUUID=", 9) == 0) {
                if (partuuid_dev(spec + 9, dev, sizeof dev) < 0) {
                    printf("*** fstab: no partition %s for %s\n", spec, dir);
                    continue;
                }
            } else
                snprintf(dev, sizeof dev, "%s", spec);
            if (strcmp(type, "swap") == 0) {
                if (swapon(dev, 0) < 0)
                    printf("*** fstab: swapon %s: %s\n", dev, strerror(errno));
                continue;
            }
            mkdir(dir, 0755);
            if (runl("/bin/busybox", "mount", "-t", type, "-o", opts, dev, dir, NULL) != 0)
                printf("*** fstab: cannot mount %s on %s\n", dev, dir);
        }
        fclose(fs);
    }
}

/* the installed system's end, after every other process has gone: swap off, the other file
 * systems unmounted (the last mounted first), the root remounted read-only, so that the next
 * boot finds it clean */
static void disk_root_down(void)
{
    char *m, *p, *lines[64];
    int n = 0;
    FILE *sw;
    char line[256], dev[200];
    if (!installed)
        return;
    sync();
    if ((sw = fopen("/proc/swaps", "r"))) {
        while (fgets(line, sizeof line, sw))
            if (line[0] == '/' && sscanf(line, "%199s", dev) == 1)
                swapoff(dev);
        fclose(sw);
    }
    if ((m = read_file("/proc/mounts", NULL))) {
        for (p = strtok(m, "\n"); p && n < 64; p = strtok(NULL, "\n"))
            lines[n++] = p;
        while (n-- > 0) {
            char src[200], dir[200];
            if (sscanf(lines[n], "%199s %199s", src, dir) != 2)
                continue;
            if (!strcmp(dir, "/") || !strcmp(dir, "/dev") || !strcmp(dir, "/proc") || !strcmp(dir, "/sys"))
                continue;
            umount2(dir, 0);
        }
        free(m);
    }
    sync();
    if (mount("", "/", "", MS_REMOUNT | MS_RDONLY, NULL) < 0) {
        snprintf(line, sizeof line, "*** cannot remount the root read-only: %s\n", strerror(errno));
        write(1, line, strlen(line));
    } else
        write(1, "*** root file system remounted read-only\n", 41);
}

static void power_off(void)
{
    fflush(NULL);
    /* an installed system: every other process ended first, so that the root can go
     * read-only */
    if (installed) {
        kill(-1, SIGTERM);
        sleep(1);
        kill(-1, SIGKILL);
        for (int i = 0; i < 40 && waitpid(-1, NULL, WNOHANG) >= 0; i++)
            usleep(50000);
        disk_root_down();
    }
    /* let the console UART send what was printed: reboot(2) would cut the last line */
    tcdrain(1);
    usleep(200000);
    sync();
    reboot(RB_AUTOBOOT);
    for (;;)
        pause();
}

/*
 * halt, poweroff and reboot (busybox: without -f they signal PID 1, as busybox init
 * expects: SIGUSR1, SIGUSR2, SIGTERM).  JWM's menu has "Shut down" and "Reboot" (poweroff
 * and reboot as the session's user: /etc/busybox.conf lets every user run them setuid
 * root).  The handler ends every other process (SIGTERM, then SIGKILL after a second),
 * syncs and calls reboot(2).  The kernel has no ACPI, so it cannot power the machine off
 * (RB_POWER_OFF only halts it); under a hypervisor (QEMU: the "hypervisor" CPU flag)
 * poweroff resets instead, and QEMU, started with -no-reboot, exits.
 */
static int under_hypervisor;

static void say(const char *s)
{
    write(1, s, strlen(s));
}

static void on_shutdown_signal(int sig)
{
    int how = sig == SIGTERM ? RB_AUTOBOOT : sig == SIGUSR2 ? RB_POWER_OFF : RB_HALT_SYSTEM;
    say(sig == SIGTERM ? "\n*** reboot requested: stopping every process\n"
        : sig == SIGUSR2 ? "\n*** poweroff requested: stopping every process\n"
        : "\n*** halt requested: stopping every process\n");
    kill(-1, SIGTERM);
    sleep(1);
    kill(-1, SIGKILL);
    /* reap them all (every process is a child of PID 1 by now) before printing: the death
     * of the console shell hangs the console up, which drops what is still unsent; at
     * most 2 s, for a process stuck in the kernel */
    for (int i = 0; i < 40 && waitpid(-1, NULL, WNOHANG) >= 0; i++)
        usleep(50000);
    if (how == RB_POWER_OFF && under_hypervisor) {
        say("*** no ACPI power-off: resetting instead (QEMU -no-reboot exits)\n");
        how = RB_AUTOBOOT;
    } else
        say(how == RB_AUTOBOOT ? "*** rebooting\n" : "*** halting: the machine can be switched off\n");
    disk_root_down();
    tcdrain(1);
    usleep(200000);
    sync();
    reboot(how);
    for (;;)
        pause();
}

static void catch_shutdown_signals(void)
{
    struct sigaction sa;
    char *s = read_file("/proc/cpuinfo", NULL);
    under_hypervisor = s && strstr(s, " hypervisor");
    free(s);
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_shutdown_signal;
    sigfillset(&sa.sa_mask);
    sigaction(SIGUSR1, &sa, NULL);
    sigaction(SIGUSR2, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
}

/* send FILE to the host if it exists; its status (0 when it does not exist) */
static int send_if_exists(const char *file)
{
    return exists(file) ? runl("send-file", file, NULL) : 0;
}

/* the user the graphical mode without a login runs as: the live image's console user, or
 * the installation's (UID 1000) */
static const char *console_user(void)
{
    struct passwd *pw;
    if (installed && (pw = getpwuid(1000)))
        return pw->pw_name;
    return CONSOLE_USER;
}

int main(void)
{
    char *s, *p, *primary = NULL;
    mount("devtmpfs", "/dev", "devtmpfs", 0, NULL);
    /* the pseudo terminals of the terminal emulator (mlterm opens /dev/ptmx, the kernel's
     * CONFIG_UNIX98_PTYS; the slaves appear under /dev/pts) */
    mkdir("/dev/pts", 0755);
    mount("devpts", "/dev/pts", "devpts", 0, "mode=620,ptmxmode=666");
    mount("proc", "/proc", "proc", 0, NULL);
    mount("sysfs", "/sys", "sysfs", 0, NULL);
    /* installed on a disk: the root is ext4 (the live image's is a ramfs); checked and made
     * writable before anything writes to it */
    {
        struct statfs sf;
        installed = statfs("/", &sf) == 0 && sf.f_type == 0xEF53;    /* EXT4_SUPER_MAGIC */
    }
    if (installed)
        disk_root_up();
    /* the applets' links: made at every boot of the live image; on a disk they stay (made at
     * the first boot) */
    if (!installed || !exists("/bin/ls"))
        runl("/bin/busybox", "--install", "-s", NULL);
    /* the kernel gives PID 1 no PATH; busybox's default, so that the shells see the same */
    if (!getenv("PATH"))
        setenv("PATH", "/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin", 1);
    /* HOME (the kernel gives PID 1 HOME=/; the file manager nnn keeps its state in
     * $HOME/.config/nnn) and nnn's opener: Enter on a file runs busybox vi on it (nnn's
     * default is xdg-open, which the image has not) */
    setenv("HOME", "/root", 1);
    setenv("NNN_OPENER", "vi", 0);
    /* -c: the opener is a terminal program, run in the foreground (without it nnn starts the
     * opener detached from the terminal, as for a GUI program, and vi cannot run there) */
    setenv("NNN_OPTS", "c", 0);
    chdir("/root");
    catch_shutdown_signals();
    /* the ISO's firmware files (tcc.firmware= on GRUB's command line): mount the boot medium,
     * hand its /firmware to the firmware loader and probe again the devices that missed it,
     * before the network comes up (r8169 loads its files when the interface goes up) */
    if (!installed && is_exec("/usr/sbin/firmware-medium"))
        runl("/usr/sbin/firmware-medium", NULL);
    /* the live system: the installer's shortcut on each account's desktop, as "Install
     * Autarkeia OS" (a name with spaces, which the image's cpio list cannot carry), owned by
     * the account; xfiles shows it with the system's logo */
    if (!installed && exists("/usr/share/autarkeia/install-shortcut")) {
        static const char *homes[] = { "/home/ada", "/home/grace", "/home/dennis", NULL };
        size_t len;
        char *sc = read_file("/usr/share/autarkeia/install-shortcut", &len);
        for (int i = 0; sc && homes[i]; i++) {
            char d[96], f[128];
            struct stat st;
            int fd;
            snprintf(d, sizeof d, "%s/Desktop", homes[i]);
            if (stat(d, &st) != 0 || !S_ISDIR(st.st_mode))
                continue;
            snprintf(f, sizeof f, "%s/Install Autarkeia OS", d);
            if ((fd = open(f, O_WRONLY | O_CREAT | O_TRUNC, 0755)) < 0)
                continue;
            if (write(fd, sc, len) != (ssize_t)len)
                ;
            fchown(fd, st.st_uid, st.st_gid);
            fchmod(fd, 0755);
            close(fd);
        }
        free(sc);
    }
    /* the disk drives on the desktop (drives.c): mounted on /media, linked on each account's
     * ~/Desktop, unmounted when pulled out; and /dev/snd usable by the desktop's tray.  In
     * the background for as long as the machine runs, live or installed; its log in
     * /run/autarkeia-drives.log.  Not on a boot that only installs (tcc.install) or checks the
     * devices (tcc.devtest): those want the disks as they are */
    char *cl = first_line("/proc/cmdline"), *w1 = strstr(cl, "tcc.install"), *w2 = strstr(cl, "tcc.devtest");
    int drives = !(w1 && (w1 == cl || w1[-1] == ' ')) && !(w2 && (w2 == cl || w2[-1] == ' '));
    free(cl);
    if (drives && is_exec("/usr/sbin/autarkeia-drives")) {
        pid_t dr = fork();
        if (dr == 0) {
            int fd = open("/run/autarkeia-drives.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
            if (fd >= 0) {
                dup2(fd, 1); dup2(fd, 2);
            }
            execl("/usr/sbin/autarkeia-drives", "autarkeia-drives", (char *)NULL);
            _exit(127);
        }
    }
    /* VirtualBox: the screen follows the window (vbox-display.c), in the background for as
     * long as the machine runs; its vboxguest session is what tells VirtualBox that the
     * guest can change its screen size */
    if (exists("/dev/vboxguest") && is_exec("/usr/sbin/vbox-display")) {
        pid_t vd = fork();
        if (vd == 0) {
            execl("/usr/sbin/vbox-display", "vbox-display", (char *)NULL);
            _exit(127);
        }
    }
    network_up();
    /* A shell on the screen (tty1, keyboard) too, when there is one and /dev/console is
     * another device (the last "console=" of the command line, listed last in
     * console/active).  Not via cttyhack, which always picks that last console device. */
    s = first_line("/sys/class/tty/console/active");
    if ((p = strrchr(s, ' ')))
        primary = p + 1;
    else if (*s)
        primary = s;
    /* TERM for the curses programs (nnn): the VT is a "linux" terminal; the serial console
     * is the host's terminal emulator behind QEMU, which is xterm-compatible.  libncursesw
     * has both entries compiled in (scripts/build.sh ncurses: --with-fallbacks) */
    setenv("TERM", "linux", 1);
    /* The consoles' shells are an unprivileged user's (/etc/passwd: ada, UID 1000, home
     * /home/ada; her password, lovelace, is for the login manager and the gettys): login -f
     * skips the authentication, -p keeps the environment set above (TERM, PATH, the nnn
     * variables); login sets HOME, USER and the identity and makes the terminal the user's.
     * su (busybox is setuid root, root has no password) gives a root shell for what needs
     * it: builds, mounts, the self-hosting commands. */
    /* An installed system has no account without a password: tty1 gets a getty like
     * tty2-tty4 (its banner first), and the console a login prompt (below) */
    if (exists("/dev/tty1") && (!primary || strcmp(primary, "tty0") != 0)) {
        if (installed) {
            gettys[3].tty = "tty1";
            spawn_on_tty("/dev/tty1", (char *[]){ "/bin/busybox", "true", NULL }, 1);
        } else
            spawn_on_tty("/dev/tty1", (char *[]){ "login", "-p", "-f", CONSOLE_USER, NULL }, 1);
    }
    /* installed, the screen the primary console and the serial port a console as well: a
     * login on the serial port too (its banner first) */
    if (installed && primary && strncmp(primary, "ttyS", 4) && strstr(s, "ttyS0") && exists("/dev/ttyS0")) {
        gettys[4].tty = "ttyS0";
        spawn_on_tty("/dev/ttyS0", (char *[]){ "/bin/busybox", "true", NULL }, 1);
    }
    if (exists("/dev/tty1"))
        start_gettys();
    if (primary && strncmp(primary, "ttyS", 4) == 0)
        setenv("TERM", "xterm-256color", 1);
    free(s);
    /* the shell on /dev/console's device (cttyhack finds it: ttyS0, or tty0 = the active VT) */
    banner(stdout);
    /* tcc.selfhost=auto (run.sh --selfhost --auto): rebuild the kernel (auto=all: the toolchain
     * first, then the kernel with it; auto=test: the toolchain and tcc's test suite, no
     * kernel), send the results to the host and shut down, no shell */
    s = first_line("/proc/cmdline");
    if ((p = strstr(s, "tcc.selfhost=")) && (p == s || p[-1] == ' ')) {
        char *mode = p + strlen("tcc.selfhost=");
        int rc = 0;
        if ((p = strchr(mode, ' ')))
            *p = 0;
        printf("*** tcc.selfhost=%s: automatic self-hosting run\n", mode);
        if (strcmp(mode, "all") == 0)
            rc = runl("build-toolchain", NULL);
        else if (strcmp(mode, "test") == 0)
            rc = runl("build-toolchain", "--test", NULL);
        if (strcmp(mode, "test") == 0) {
            int r;
            if ((r = send_if_exists("/build/build-toolchain.log")))
                rc = r;
            if ((r = send_if_exists("/build/tcc-test.log")))
                rc = r;
        } else {
            if (rc == 0)
                rc = runl("build-kernel", NULL);
            if (rc == 0)
                rc = runl("send-file", "/build/linux/arch/x86/boot/bzImage", "/build/build-kernel.log", NULL);
            else {
                send_if_exists("/build/build-kernel.log");
                send_if_exists("/build/build-toolchain.log");
            }
        }
        printf("*** self-hosting run finished with status %d, shutting down\n", rc);
        power_off();
    }
    /* tcc.devtest (scripts/devices-test.sh, run.sh APPEND=tcc.devtest[=http:PORT]): run the
     * device checks and shut down, no shell */
    if ((p = strstr(s, "tcc.devtest")) && (p == s || p[-1] == ' ')) {
        int rc = runl("devices-test", NULL);
        printf("*** devices-test finished with status %d, shutting down\n", rc);
        power_off();
    }
    /* tcc.install (the ISO's "Install Autarkeia OS to a hard disk"): the installer on this
     * console (as root, text mode), then the usual shell; tcc.install=auto (the installer
     * test): the unattended install onto the disk marked TCC-INSTALL-DISK, then power off */
    if (!installed && (p = strstr(s, "tcc.install")) && (p == s || p[-1] == ' ')) {
        int rc;
        char *au = strstr(s, "tcc.install=auto"), *up = strstr(s, "tcc.install=upgrade");
        if ((au && (au == s || au[-1] == ' ')) || (up && (up == s || up[-1] == ' '))) {
            /* =auto: install onto the marked disk; =upgrade: upgrade the one installed disk */
            rc = au && (au == s || au[-1] == ' ') ? runl("/usr/sbin/autarkeia-install", "--auto", NULL)
                                                  : runl("/usr/sbin/autarkeia-install", "--upgrade", "--auto", NULL);
            printf("*** install: finished with status %d, shutting down\n", rc);
            power_off();
        }
        printf("*** tcc.install: the hard disk installer (autarkeia-install; Ctrl-C leaves it, nothing is written before you type the disk's name)\n");
        wait_for(spawn_on_tty(NULL, (char *[]){ "cttyhack", "/usr/sbin/autarkeia-install", NULL }, 0));
        printf("*** installer finished; this is the live system's shell (reboot to start the installed system)\n");
    }
    /* tcc.startx[=URL] (run.sh --startx, APPEND=tcc.startx=URL): the graphical mode from the
     * start: startx (the X server on the screen and links -g on it, userland/startx.c),
     * detached, its messages on this console; the shell below is there as usual */
    if ((p = strstr(s, "tcc.startx")) && (p == s || p[-1] == ' ')) {
        char *url = NULL, *e;
        p += strlen("tcc.startx");
        if (*p == '=') {
            url = p + 1;
            if ((e = strchr(url, ' ')))
                *e = 0;
        }
        char cmd[512];
        printf("*** tcc.startx: starting the graphical mode (startx%s%s)\n", url ? " " : "", url ? url : "");
        /* as the user, like a startx typed in a shell: su (root asks no password) runs the
         * command through the user's shell; Xfbdev is setuid root for its part */
        snprintf(cmd, sizeof cmd, "startx%s%s", url ? " " : "", url ? url : "");
        spawn_on_tty(NULL, (char *[]){ "su", (char *)console_user(), "-c", cmd, NULL }, 0);
    }
    /* tcc.xdm (run.sh --xdm, the ISO's default entry): the graphical login: xdm starts the X
     * server on tty5 (/etc/X11/xdm/Xservers), shows its greeter with the helper text, and
     * runs the session (links -g, /etc/X11/xdm/Xsession) as whoever logs in; back to the
     * greeter when the session ends.  Its log is /tmp/xdm.log. */
    if ((p = strstr(s, "tcc.xdm")) && (p == s || p[-1] == ' ') && (p[7] == 0 || p[7] == ' ')) {
        if (is_exec("/usr/bin/xdm")) {
            printf("*** tcc.xdm: starting the graphical login (xdm, log /tmp/xdm.log)\n");
            spawn_on_tty(NULL, (char *[]){ "xdm", "-nodaemon", "-config", "/etc/X11/xdm/xdm-config", NULL }, 0);
        } else
            printf("*** tcc.xdm: no /usr/bin/xdm in this image (scripts/build.sh xdm)\n");
    }
    free(s);
    /* installed: a login prompt on the console, again after every session (poweroff or
     * reboot ends the machine); live: ada's shell, and its end reboots */
    if (installed)
        for (;;) {
            wait_for(spawn_on_tty(NULL, (char *[]){ "cttyhack", "login", "-p", NULL }, 0));
            sleep(1);
        }
    wait_for(spawn_on_tty(NULL, (char *[]){ "cttyhack", "login", "-p", "-f", CONSOLE_USER, NULL }, 0));
    printf("*** shell exited, rebooting\n");
    power_off();
    return 0;
}
