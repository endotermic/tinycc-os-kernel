/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * autarkeia-tray: the status icons of the graphical session, in JWM's tray (its <Dock/>, the
 * freedesktop.org system tray): Wi-Fi, Bluetooth and sound.  Plain Xlib, drawn at the tray's
 * height; static, musl, built by tcc (scripts/build.sh tray).  JWM starts it with the session
 * (/etc/system.jwmrc).  An icon whose hardware is not there stays hidden (XEmbed unmapped).
 *
 *   Wi-Fi      four bars, cyan as strong as the link (iw dev IFACE link: signal, SSID), grey with
 *              a cross when not connected.  Click: a terminal with the wifi tool (as root: the
 *              networks in range, the state, how to join one)
 *   Bluetooth  the rune, blue when an adapter is up and not blocked (sysfs, rfkill), grey when
 *              not, a dot while a device is connected.  Click: its details
 *   Sound      a speaker with 0-3 waves for the volume of the first sound card's master control
 *              (the ALSA control interface, /dev/snd/controlC0: "Master", else "PCM", else the
 *              first playback volume), a red cross when muted.  Click: mute or unmute; the wheel:
 *              the volume up or down by 5%
 * A right click on any of them shows its details; a click elsewhere or Escape closes them.
 * The state is read every 3 s.  When the tray goes away (JWM restarts), the icons dock again
 * when it is back.
 *
 * Usage: autarkeia-tray [--wifi-only|--no-wifi|--no-bluetooth|--no-sound] [--once]
 *   --once  print the state of the three as text and exit (tests)
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <dirent.h>
#include <poll.h>
#include <signal.h>
#include <time.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <sound/asound.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>

/* ---- the state ------------------------------------------------------------------------------ */

struct wifi { int present, connected, bars, dbm; char iface[32], ssid[96]; };
struct bt { int present, up, blocked, conns; char name[64], addr[32]; };
struct snd { int present, muted, percent; char card[64], ctl[64]; };

static int read_line(const char *path, char *out, size_t len)
{
    FILE *f = fopen(path, "r");
    out[0] = 0;
    if (!f)
        return -1;
    if (!fgets(out, len, f))
        out[0] = 0;
    fclose(f);
    out[strcspn(out, "\n")] = 0;
    return 0;
}

/* the first line of a command's output that starts with WHAT (after spaces), into out */
static void command_lines(char *const argv[], void (*each)(const char *line, void *arg), void *arg)
{
    int p[2];
    pid_t pid;
    FILE *f;
    char line[512];
    if (pipe(p) < 0)
        return;
    if ((pid = fork()) == 0) {
        int dn = open("/dev/null", O_RDWR);
        dup2(p[1], 1);
        dup2(dn, 2);
        close(p[0]);
        execvp(argv[0], argv);
        _exit(127);
    }
    close(p[1]);
    if (pid < 0) {
        close(p[0]);
        return;
    }
    if ((f = fdopen(p[0], "r"))) {
        while (fgets(line, sizeof line, f))
            each(line, arg);
        fclose(f);
    } else
        close(p[0]);
    waitpid(pid, NULL, 0);
}

static void iw_line(const char *line, void *arg)
{
    struct wifi *w = arg;
    while (*line == ' ' || *line == '\t')
        line++;
    if (!strncmp(line, "Connected to", 12))
        w->connected = 1;
    else if (!strncmp(line, "SSID: ", 6)) {
        snprintf(w->ssid, sizeof w->ssid, "%s", line + 6);
        w->ssid[strcspn(w->ssid, "\n")] = 0;
    } else if (!strncmp(line, "signal: ", 8))
        w->dbm = atoi(line + 8);
}

static void read_wifi(struct wifi *w)
{
    DIR *d = opendir("/sys/class/net");
    struct dirent *e;
    char p[300];
    memset(w, 0, sizeof *w);
    if (!d)
        return;
    /* the first interface with a wireless directory (a real card before mac80211_hwsim's) */
    while ((e = readdir(d))) {
        if (e->d_name[0] == '.')
            continue;
        snprintf(p, sizeof p, "/sys/class/net/%s/wireless", e->d_name);
        if (access(p, F_OK) == 0 && !w->present) {
            snprintf(w->iface, sizeof w->iface, "%s", e->d_name);
            w->present = 1;
        }
    }
    closedir(d);
    if (!w->present)
        return;
    command_lines((char *[]){ "iw", "dev", w->iface, "link", NULL }, iw_line, w);
    /* bars from the signal: -50 dBm and better 4, -60 3, -70 2, -80 1 */
    if (w->connected)
        w->bars = w->dbm >= -50 ? 4 : w->dbm >= -60 ? 3 : w->dbm >= -70 ? 2 : 1;
}

static void read_bt(struct bt *b)
{
    DIR *d = opendir("/sys/class/bluetooth");
    struct dirent *e;
    char p[300], v[64], adapter[32] = "";
    memset(b, 0, sizeof *b);
    if (!d)
        return;
    while ((e = readdir(d))) {
        if (!strncmp(e->d_name, "hci", 3) && !strchr(e->d_name, ':') && !*adapter)
            snprintf(adapter, sizeof adapter, "%s", e->d_name);
        else if (!strncmp(e->d_name, "hci", 3) && strchr(e->d_name, ':'))
            b->conns++;               /* hci0:N: a connection of the adapter */
    }
    closedir(d);
    if (!*adapter)
        return;
    b->present = 1;
    snprintf(b->name, sizeof b->name, "%s", adapter);
    snprintf(p, sizeof p, "/sys/class/bluetooth/%s/address", adapter);
    read_line(p, b->addr, sizeof b->addr);
    /* up: the adapter's rfkill switch not blocked (soft or hard) */
    b->up = 1;
    if ((d = opendir("/sys/class/rfkill"))) {
        while ((e = readdir(d))) {
            char t[32];
            if (e->d_name[0] == '.')
                continue;
            snprintf(p, sizeof p, "/sys/class/rfkill/%s/type", e->d_name);
            read_line(p, t, sizeof t);
            if (strcmp(t, "bluetooth"))
                continue;
            snprintf(p, sizeof p, "/sys/class/rfkill/%s/soft", e->d_name);
            read_line(p, v, sizeof v);
            if (atoi(v))
                b->blocked = 1;
            snprintf(p, sizeof p, "/sys/class/rfkill/%s/hard", e->d_name);
            read_line(p, v, sizeof v);
            if (atoi(v))
                b->blocked = 1;
        }
        closedir(d);
    }
    if (b->blocked)
        b->up = 0;
}

/* ---- sound: the ALSA control interface -------------------------------------------------------- */

static int snd_fd = -1;
static struct snd_ctl_elem_id vol_id, sw_id;
static long vol_min, vol_max;
static int have_vol, have_sw;

/* find the master volume and its switch on card 0 (once; again when the card was missing) */
static void snd_open(struct snd *s)
{
    struct snd_ctl_elem_list list;
    struct snd_ctl_elem_id *ids;
    struct snd_ctl_card_info ci;
    static const char *pref[] = { "Master", "PCM", "Speaker", "Headphone", NULL };
    int best = 99, bests = 99;
    if (snd_fd >= 0)
        return;
    if ((snd_fd = open("/dev/snd/controlC0", O_RDWR | O_CLOEXEC)) < 0)
        return;
    memset(&ci, 0, sizeof ci);
    if (ioctl(snd_fd, SNDRV_CTL_IOCTL_CARD_INFO, &ci) == 0)
        snprintf(s->card, sizeof s->card, "%s", (char *)ci.name);
    memset(&list, 0, sizeof list);
    if (ioctl(snd_fd, SNDRV_CTL_IOCTL_ELEM_LIST, &list) < 0 || !list.count)
        return;
    ids = calloc(list.count, sizeof *ids);
    list.space = list.count;
    list.pids = ids;
    if (ioctl(snd_fd, SNDRV_CTL_IOCTL_ELEM_LIST, &list) < 0) {
        free(ids);
        return;
    }
    have_vol = have_sw = 0;
    for (unsigned i = 0; i < list.used; i++) {
        const char *n = (const char *)ids[i].name;
        int rank = 50;
        for (int k = 0; pref[k]; k++)
            if (!strncmp(n, pref[k], strlen(pref[k])) && n[strlen(pref[k])] == ' ')
                rank = k;
        if (strstr(n, "Playback Volume") && rank < best) {
            struct snd_ctl_elem_info info;
            memset(&info, 0, sizeof info);
            info.id = ids[i];
            if (ioctl(snd_fd, SNDRV_CTL_IOCTL_ELEM_INFO, &info) == 0 && info.type == SNDRV_CTL_ELEM_TYPE_INTEGER) {
                vol_id = ids[i];
                vol_min = info.value.integer.min;
                vol_max = info.value.integer.max;
                best = rank;
                have_vol = 1;
            }
        }
        if (strstr(n, "Playback Switch") && rank < bests) {
            sw_id = ids[i];
            bests = rank;
            have_sw = 1;
        }
    }
    free(ids);
}

static void read_snd(struct snd *s)
{
    struct snd_ctl_elem_value v;
    char card[64];
    snprintf(card, sizeof card, "%s", s->card);
    memset(s, 0, sizeof *s);
    snprintf(s->card, sizeof s->card, "%s", card);
    snd_open(s);
    if (snd_fd < 0 || !have_vol)
        return;
    s->present = 1;
    snprintf(s->ctl, sizeof s->ctl, "%s", (char *)vol_id.name);
    memset(&v, 0, sizeof v);
    v.id = vol_id;
    if (ioctl(snd_fd, SNDRV_CTL_IOCTL_ELEM_READ, &v) == 0 && vol_max > vol_min)
        s->percent = (int)(((v.value.integer.value[0] - vol_min) * 200 + (vol_max - vol_min)) / (2 * (vol_max - vol_min)));  /* rounded */
    if (have_sw) {
        memset(&v, 0, sizeof v);
        v.id = sw_id;
        if (ioctl(snd_fd, SNDRV_CTL_IOCTL_ELEM_READ, &v) == 0)
            s->muted = !v.value.integer.value[0];
    }
}

/* every channel of the volume to PERCENT, or the switch toggled */
static void snd_set_volume(int percent)
{
    struct snd_ctl_elem_value v;
    struct snd_ctl_elem_info info;
    if (snd_fd < 0 || !have_vol)
        return;
    if (percent < 0)
        percent = 0;
    if (percent > 100)
        percent = 100;
    memset(&info, 0, sizeof info);
    info.id = vol_id;
    ioctl(snd_fd, SNDRV_CTL_IOCTL_ELEM_INFO, &info);
    memset(&v, 0, sizeof v);
    v.id = vol_id;
    for (unsigned c = 0; c < info.count && c < 128; c++)
        v.value.integer.value[c] = vol_min + ((vol_max - vol_min) * percent + 50) / 100;  /* rounded, so that 5% steps add up */
    ioctl(snd_fd, SNDRV_CTL_IOCTL_ELEM_WRITE, &v);
}

static void snd_toggle_mute(int muted)
{
    struct snd_ctl_elem_value v;
    struct snd_ctl_elem_info info;
    if (snd_fd < 0 || !have_sw)
        return;
    memset(&info, 0, sizeof info);
    info.id = sw_id;
    ioctl(snd_fd, SNDRV_CTL_IOCTL_ELEM_INFO, &info);
    memset(&v, 0, sizeof v);
    v.id = sw_id;
    for (unsigned c = 0; c < info.count && c < 128; c++)
        v.value.integer.value[c] = muted ? 1 : 0;
    ioctl(snd_fd, SNDRV_CTL_IOCTL_ELEM_WRITE, &v);
}

/* ---- X: the tray icons -------------------------------------------------------------------------- */

enum { WIFI, BT, SND, NICONS };
struct icon { Window win; int shown, size, enabled, docked; };
static struct icon icons[NICONS];
static Display *dpy;
static int scr;
static Window root, popup;
static int popup_for = -1;
static GC gc;
static XFontStruct *font;
static Atom a_tray, a_opcode, a_xembed_info, a_manager;
static unsigned long c_cyan, c_grey, c_dim, c_blue, c_red, c_white, c_dark, c_bg;
static struct wifi wifi;
static struct bt bt;
static struct snd snd;

static unsigned long color(const char *spec)
{
    XColor c, exact;
    if (XAllocNamedColor(dpy, DefaultColormap(dpy, scr), spec, &c, &exact))
        return c.pixel;
    return WhitePixel(dpy, scr);
}

/* dock the icon window into the tray when there is one */
static void dock(int i)
{
    Window tray;
    XEvent ev;
    char name[32];
    if (!icons[i].win)
        return;
    snprintf(name, sizeof name, "_NET_SYSTEM_TRAY_S%d", scr);
    a_tray = XInternAtom(dpy, name, False);
    tray = XGetSelectionOwner(dpy, a_tray);
    if (tray == None)
        return;
    memset(&ev, 0, sizeof ev);
    ev.xclient.type = ClientMessage;
    ev.xclient.window = tray;
    ev.xclient.message_type = a_opcode;
    ev.xclient.format = 32;
    ev.xclient.data.l[0] = CurrentTime;
    ev.xclient.data.l[1] = 0;                 /* SYSTEM_TRAY_REQUEST_DOCK */
    ev.xclient.data.l[2] = icons[i].win;
    XSendEvent(dpy, tray, False, NoEventMask, &ev);
    XSync(dpy, False);
    icons[i].docked = 1;
}

static void close_popup(void);

/* an icon shown or hidden: JWM's dock shows every window docked in it whatever XEmbed's mapped
 * flag says, and lets go of one only when it is destroyed, so a hidden icon (a device that is
 * not there: no Bluetooth controller, no sound card) has no window at all, and showing it again
 * docks a new one */
static void set_shown(int i, int shown)
{
    long info[2] = { 0, 1 };                  /* XEmbed version 0, XEMBED_MAPPED */
    XSetWindowAttributes a;
    if (shown && !icons[i].win) {
        a.background_pixmap = ParentRelative; /* the tray's own background shows through */
        a.event_mask = ExposureMask | ButtonPressMask | StructureNotifyMask;
        icons[i].size = 24;
        icons[i].win = XCreateWindow(dpy, root, 0, 0, 24, 24, 0, CopyFromParent, InputOutput, CopyFromParent,
                                     CWBackPixmap | CWEventMask, &a);
        XStoreName(dpy, icons[i].win, i == WIFI ? "Wi-Fi" : i == BT ? "Bluetooth" : "Sound");
        XChangeProperty(dpy, icons[i].win, a_xembed_info, a_xembed_info, 32, PropModeReplace, (unsigned char *)info, 2);
        icons[i].docked = 0;
        dock(i);
    } else if (!shown && icons[i].win) {
        if (popup_for == i)
            close_popup();
        XDestroyWindow(dpy, icons[i].win);
        icons[i].win = 0;
        icons[i].docked = 0;
    }
    icons[i].shown = shown;
}

static void draw_wifi(Window w, int s)
{
    int n = 4, gap = s / 10 > 1 ? s / 10 : 1, bw = (s - 4 - gap * (n - 1)) / n, x0 = (s - (bw * n + gap * (n - 1))) / 2;
    for (int k = 0; k < n; k++) {
        int h = (s - 6) * (k + 1) / n, x = x0 + k * (bw + gap), y = s - 3 - h;
        int lit = wifi.connected && k < wifi.bars;
        XSetForeground(dpy, gc, c_dark);
        XFillRectangle(dpy, w, gc, x - 1, y - 1, bw + 2, h + 2);
        XSetForeground(dpy, gc, lit ? c_cyan : c_dim);
        XFillRectangle(dpy, w, gc, x, y, bw, h);
    }
    if (!wifi.connected) {                    /* a small cross in the top left */
        int c = s / 3;
        XSetForeground(dpy, gc, c_grey);
        XSetLineAttributes(dpy, gc, s > 20 ? 2 : 1, LineSolid, CapRound, JoinRound);
        XDrawLine(dpy, w, gc, 3, 3, 3 + c, 3 + c);
        XDrawLine(dpy, w, gc, 3 + c, 3, 3, 3 + c);
    }
}

static void draw_bt(Window w, int s)
{
    /* the rune: a vertical stem and two closed arrows to the right */
    int cx = s / 2 - 1, t = 3, b = s - 4, h = b - t, r = s / 5;
    XPoint p[6] = {
        { cx - r, t + h / 4 }, { cx + r, t + 3 * h / 4 }, { cx, b }, { cx, t }, { cx + r, t + h / 4 }, { cx - r, t + 3 * h / 4 }
    };
    unsigned long col = bt.up ? c_blue : c_grey;
    XSetLineAttributes(dpy, gc, s > 20 ? 4 : 3, LineSolid, CapRound, JoinRound);
    XSetForeground(dpy, gc, c_dark);
    XDrawLines(dpy, w, gc, p, 6, CoordModeOrigin);
    XSetLineAttributes(dpy, gc, s > 20 ? 2 : 1, LineSolid, CapRound, JoinRound);
    XSetForeground(dpy, gc, col);
    XDrawLines(dpy, w, gc, p, 6, CoordModeOrigin);
    if (bt.conns) {
        XSetForeground(dpy, gc, c_cyan);
        XFillArc(dpy, w, gc, s - 8, s - 8, 6, 6, 0, 360 * 64);
    }
}

static void draw_snd(Window w, int s)
{
    int m = s / 2, u = s / 8 > 1 ? s / 8 : 1;
    XPoint sp[6] = { { 2, m - u }, { 2 + 2 * u, m - u }, { 2 + 4 * u, m - 3 * u }, { 2 + 4 * u, m + 3 * u }, { 2 + 2 * u, m + u }, { 2, m + u } };
    XSetForeground(dpy, gc, c_dark);
    XSetLineAttributes(dpy, gc, 3, LineSolid, CapRound, JoinRound);
    XDrawLines(dpy, w, gc, sp, 6, CoordModeOrigin);
    XSetForeground(dpy, gc, snd.muted ? c_grey : c_white);
    XFillPolygon(dpy, w, gc, sp, 6, Nonconvex, CoordModeOrigin);
    if (snd.muted) {
        int x = 2 + 5 * u, c = s / 4;
        XSetForeground(dpy, gc, c_red);
        XSetLineAttributes(dpy, gc, s > 20 ? 3 : 2, LineSolid, CapRound, JoinRound);
        XDrawLine(dpy, w, gc, x, m - c / 2 - 1, x + c, m + c / 2 - 1);
        XDrawLine(dpy, w, gc, x + c, m - c / 2 - 1, x, m + c / 2 - 1);
        return;
    }
    /* the waves: one per third of the volume */
    XSetLineAttributes(dpy, gc, s > 20 ? 2 : 1, LineSolid, CapRound, JoinRound);
    for (int k = 0; k < 3; k++) {
        int r = (k + 1) * (s / 7) + u, lit = snd.percent > k * 33;
        XSetForeground(dpy, gc, lit ? c_cyan : c_dim);
        XDrawArc(dpy, w, gc, 2 + 4 * u - r, m - r, 2 * r, 2 * r, -45 * 64, 90 * 64);
    }
}

static void redraw(int i)
{
    Window w = icons[i].win;
    int s = icons[i].size;
    if (!icons[i].enabled || !w)
        return;
    XClearWindow(dpy, w);
    if (i == WIFI)
        draw_wifi(w, s);
    else if (i == BT)
        draw_bt(w, s);
    else
        draw_snd(w, s);
}

/* ---- the details panel ------------------------------------------------------------------------ */

static void details(int i, char lines[][128], int *n)
{
    *n = 0;
    if (i == WIFI) {
        snprintf(lines[(*n)++], 128, "Wi-Fi: %s", wifi.iface);
        if (wifi.connected) {
            snprintf(lines[(*n)++], 128, "connected to \"%s\"", wifi.ssid);
            snprintf(lines[(*n)++], 128, "signal %d dBm (%d of 4)", wifi.dbm, wifi.bars);
        } else
            snprintf(lines[(*n)++], 128, "not connected");
        snprintf(lines[(*n)++], 128, "click: the wifi tool (scan, connect)");
    } else if (i == BT) {
        snprintf(lines[(*n)++], 128, "Bluetooth: %s %s", bt.name, bt.addr);
        snprintf(lines[(*n)++], 128, "%s", bt.blocked ? "blocked (rfkill)" : bt.up ? "on" : "off");
        snprintf(lines[(*n)++], 128, "%d connection%s", bt.conns, bt.conns == 1 ? "" : "s");
    } else {
        snprintf(lines[(*n)++], 128, "Sound: %s", *snd.card ? snd.card : "card 0");
        snprintf(lines[(*n)++], 128, "%s: %d%%%s", snd.ctl, snd.percent, snd.muted ? ", muted" : "");
        snprintf(lines[(*n)++], 128, "click: mute / unmute, wheel: volume");
    }
}

static void close_popup(void)
{
    if (popup != None) {
        XDestroyWindow(dpy, popup);
        popup = None;
        popup_for = -1;
    }
}

static void draw_popup(void)
{
    char lines[8][128];
    int n;
    if (popup == None)
        return;
    details(popup_for, lines, &n);
    XClearWindow(dpy, popup);
    XSetForeground(dpy, gc, c_white);
    for (int k = 0; k < n; k++)
        XDrawString(dpy, popup, gc, 8, 6 + font->ascent + k * (font->ascent + font->descent + 2), lines[k], strlen(lines[k]));
}

static void open_popup(int i)
{
    char lines[8][128];
    int n, w = 0, h, x, y, rx, ry;
    Window child;
    XSetWindowAttributes a;
    close_popup();
    details(i, lines, &n);
    for (int k = 0; k < n; k++) {
        int tw = XTextWidth(font, lines[k], strlen(lines[k]));
        if (tw > w)
            w = tw;
    }
    w += 16;
    h = n * (font->ascent + font->descent + 2) + 12;
    XTranslateCoordinates(dpy, icons[i].win, root, 0, 0, &rx, &ry, &child);
    x = rx + icons[i].size / 2 - w / 2;
    y = ry - h - 4;                            /* above the tray at the bottom */
    if (y < 0)
        y = ry + icons[i].size + 4;
    if (x + w > DisplayWidth(dpy, scr))
        x = DisplayWidth(dpy, scr) - w - 2;
    if (x < 0)
        x = 2;
    a.override_redirect = True;
    a.background_pixel = c_bg;
    a.border_pixel = c_cyan;
    a.event_mask = ExposureMask | ButtonPressMask | KeyPressMask;
    popup = XCreateWindow(dpy, root, x, y, w, h, 1, CopyFromParent, InputOutput, CopyFromParent,
                          CWOverrideRedirect | CWBackPixel | CWBorderPixel | CWEventMask, &a);
    popup_for = i;
    XMapRaised(dpy, popup);
    XGrabPointer(dpy, popup, False, ButtonPressMask, GrabModeAsync, GrabModeAsync, None, None, CurrentTime);
    XGrabKeyboard(dpy, popup, False, GrabModeAsync, GrabModeAsync, CurrentTime);
}

/* ---- actions ------------------------------------------------------------------------------- */

static void spawn(char *const argv[])
{
    pid_t pid = fork();
    if (pid == 0) {
        setsid();
        if (fork() == 0) {
            execvp(argv[0], argv);
            _exit(127);
        }
        _exit(0);
    }
    if (pid > 0)
        waitpid(pid, NULL, 0);
}

static void refresh(void)
{
    read_wifi(&wifi);
    read_bt(&bt);
    read_snd(&snd);
    if (icons[WIFI].enabled)
        set_shown(WIFI, wifi.present);
    if (icons[BT].enabled)
        set_shown(BT, bt.present);
    if (icons[SND].enabled)
        set_shown(SND, snd.present);
    for (int i = 0; i < NICONS; i++)
        redraw(i);
    draw_popup();
    XFlush(dpy);
}

static void click(int i, int button)
{
    if (button == 3) {
        if (popup_for == i)
            close_popup();
        else
            open_popup(i);
        draw_popup();
        return;
    }
    if (i == SND) {
        if (button == 1)
            snd_toggle_mute(snd.muted);
        else if (button == 4)
            snd_set_volume(snd.percent + 5);
        else if (button == 5)
            snd_set_volume(snd.percent - 5);
        refresh();
    } else if (i == WIFI && button == 1)
        spawn((char *[]){ "mlterm", "-T", "Wi-Fi", "-e", "su", "-c",
                          "wifi scan; echo; wifi; echo; echo 'join one: wifi connect NAME PASSWORD'; exec sh", "root", NULL });
    else if (i == BT && button == 1) {
        open_popup(i);
        draw_popup();
    }
}

static int which(Window w)
{
    for (int i = 0; i < NICONS; i++)
        if (icons[i].win == w)
            return i;
    return -1;
}

int main(int argc, char **argv)
{
    int once = 0;
    for (int i = 0; i < NICONS; i++)
        icons[i].enabled = 1;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--once")) once = 1;
        else if (!strcmp(argv[i], "--no-wifi")) icons[WIFI].enabled = 0;
        else if (!strcmp(argv[i], "--no-bluetooth")) icons[BT].enabled = 0;
        else if (!strcmp(argv[i], "--no-sound")) icons[SND].enabled = 0;
        else if (!strcmp(argv[i], "--wifi-only")) icons[BT].enabled = icons[SND].enabled = 0;
        else {
            fprintf(stderr, "usage: autarkeia-tray [--no-wifi] [--no-bluetooth] [--no-sound] [--once]\n");
            return 2;
        }
    }
    signal(SIGCHLD, SIG_IGN);
    if (once) {
        read_wifi(&wifi);
        read_bt(&bt);
        read_snd(&snd);
        printf("wifi: %s %s%s%s signal %d dBm bars %d\n", wifi.present ? "present" : "absent", wifi.iface,
               wifi.connected ? " connected to " : " not connected", wifi.connected ? wifi.ssid : "", wifi.dbm, wifi.bars);
        printf("bluetooth: %s %s %s %s connections %d\n", bt.present ? "present" : "absent", bt.name, bt.addr,
               bt.blocked ? "blocked" : bt.up ? "on" : "off", bt.conns);
        printf("sound: %s %s \"%s\" %d%%%s\n", snd.present ? "present" : "absent", snd.card, snd.ctl, snd.percent, snd.muted ? " muted" : "");
        return 0;
    }
    if (!(dpy = XOpenDisplay(NULL))) {
        fprintf(stderr, "autarkeia-tray: cannot open the display\n");
        return 1;
    }
    scr = DefaultScreen(dpy);
    root = RootWindow(dpy, scr);
    a_opcode = XInternAtom(dpy, "_NET_SYSTEM_TRAY_OPCODE", False);
    a_xembed_info = XInternAtom(dpy, "_XEMBED_INFO", False);
    a_manager = XInternAtom(dpy, "MANAGER", False);
    c_cyan = color("#00e5ff");
    c_grey = color("#9aa4ac");
    c_dim = color("#4a5560");
    c_blue = color("#3d9bff");
    c_red = color("#ff4a4a");
    c_white = color("#f0f4f6");
    c_dark = color("#05121a");
    c_bg = color("#0a1820");
    if (!(font = XLoadQueryFont(dpy, "fixed")))
        font = XQueryFont(dpy, XGContextFromGC(DefaultGC(dpy, scr)));
    gc = XCreateGC(dpy, root, 0, NULL);
    XSetFont(dpy, gc, font->fid);
    XSelectInput(dpy, root, StructureNotifyMask);
    refresh();                                  /* makes and docks the icons of the devices there are */
    for (;;) {
        struct pollfd pf = { ConnectionNumber(dpy), POLLIN, 0 };
        while (XPending(dpy)) {
            XEvent ev;
            int i;
            XNextEvent(dpy, &ev);
            switch (ev.type) {
            case Expose:
                if (ev.xexpose.window == popup)
                    draw_popup();
                else if ((i = which(ev.xexpose.window)) >= 0 && ev.xexpose.count == 0)
                    redraw(i);
                break;
            case ConfigureNotify:
                if ((i = which(ev.xconfigure.window)) >= 0) {
                    icons[i].size = ev.xconfigure.width < ev.xconfigure.height ? ev.xconfigure.width : ev.xconfigure.height;
                    redraw(i);
                }
                break;
            case ButtonPress:
                if (ev.xbutton.window == popup || popup != None) {
                    /* any click while the panel is open closes it (inside or outside) */
                    int was = popup_for;
                    close_popup();
                    XUngrabPointer(dpy, CurrentTime);
                    XUngrabKeyboard(dpy, CurrentTime);
                    i = which(ev.xbutton.subwindow);
                    (void)was;
                } else if ((i = which(ev.xbutton.window)) >= 0)
                    click(i, ev.xbutton.button);
                break;
            case KeyPress:
                close_popup();
                XUngrabPointer(dpy, CurrentTime);
                XUngrabKeyboard(dpy, CurrentTime);
                break;
            case ClientMessage:
                /* a (new) tray announces itself: dock again */
                if (ev.xclient.message_type == a_manager)
                    for (i = 0; i < NICONS; i++)
                        if (icons[i].enabled && icons[i].win)
                            dock(i);
                break;
            case ReparentNotify:
                /* back on the root window: the tray went away */
                if ((i = which(ev.xreparent.window)) >= 0 && ev.xreparent.parent == root)
                    icons[i].docked = 0;
                break;
            }
        }
        if (poll(&pf, 1, 3000) == 0) {
            /* every 3 s: the state, and docking the icons the tray does not hold yet */
            for (int i = 0; i < NICONS; i++)
                if (icons[i].enabled && icons[i].win && !icons[i].docked)
                    dock(i);
            refresh();
        }
    }
}
