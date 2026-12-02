#!/usr/bin/tcc -run
/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * autarkeia-sync [--no-pull] [--all | COMPONENT...] - bring the installed system's project
 * tree up to date (docs/INSTALLER.md, stage 4; a C script run by tcc, as root).
 *
 * /usr/src/autarkeia is a clone of the project repository (made by the installer from the
 * ISO's bundle, origin https://github.com/endotermic/tinycc-os-kernel).  This does on the
 * guest what scripts/fetch.sh and scripts/patch.sh do on a host:
 *  1. git pull --ff-only in /usr/src/autarkeia (not with --no-pull);
 *  2. for each component named (default: tinycc and make, the toolchain's; --all: every
 *     component of sources.lock, the kernel and the graphical stack included, gigabytes),
 *     src/<component> at the commit sources.lock pins: a git component fetched shallowly
 *     from its first URL (remote "upstream") into branch base; a release tarball downloaded
 *     with curl, checked against its sha256, unpacked and committed as branch base;
 *  3. patches/<component>/series applied with git am on branch patched, made from base.
 * A component whose base is at the pinned commit (or digest) and whose patched branch was made
 * from the same series is left as it is; a changed pin or series makes it again (local
 * commits on patched would be lost: they are refused, export them first, as on the host).
 * The kernel's pruned sources in /usr/src (build-kernel's) are not touched.
 *
 * Usage: autarkeia-sync [-C DIR] [--no-pull] [--all | COMPONENT...] [--list]
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/wait.h>

static char tree[256] = "/usr/src/autarkeia";

static void die(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "autarkeia-sync: error: ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    exit(1);
}

static int sh(const char *fmt, ...)
{
    char cmd[4096];
    pid_t pid;
    int st;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(cmd, sizeof cmd, fmt, ap);
    va_end(ap);
    fflush(NULL);
    if ((pid = fork()) == 0) {
        execl("/bin/sh", "sh", "-c", cmd, (char *)NULL);
        _exit(127);
    }
    while (waitpid(pid, &st, 0) < 0)
        if (errno != EINTR)
            return 127;
    return WIFEXITED(st) ? WEXITSTATUS(st) : 128;
}

/* the first line of a command's output */
static void capture(char *out, size_t len, const char *fmt, ...)
{
    char cmd[2048];
    FILE *f;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(cmd, sizeof cmd, fmt, ap);
    va_end(ap);
    out[0] = 0;
    if ((f = popen(cmd, "r"))) {
        if (fgets(out, len, f))
            out[strcspn(out, "\n")] = 0;
        pclose(f);
    }
}

struct comp { char name[64], commit[96], ref[64], url[1024]; };
static struct comp comps[128];
static int ncomps;

static void read_lock(void)
{
    char p[300], line[2048];
    FILE *f;
    snprintf(p, sizeof p, "%s/sources.lock", tree);
    if (!(f = fopen(p, "r")))
        die("no %s: is %s the project repository?", p, tree);
    while (fgets(line, sizeof line, f) && ncomps < 128) {
        struct comp *c = &comps[ncomps];
        if (line[0] == '#' || sscanf(line, "%63s %95s %63s %1023s", c->name, c->commit, c->ref, c->url) != 4)
            continue;
        ncomps++;           /* url: comma-separated, tried in order (as the host's fetch.sh) */
    }
    fclose(f);
}

static struct comp *comp_named(const char *n)
{
    for (int i = 0; i < ncomps; i++)
        if (!strcmp(comps[i].name, n))
            return &comps[i];
    return NULL;
}

#define GIT "git -c user.name=autarkeia-sync -c user.email=autarkeia-sync@localhost -c advice.detachedHead=false"

static void sync_comp(struct comp *c)
{
    char dir[400], have[128], series[400], fp[128], want[256], stamp[128];
    int tarball = !strncmp(c->commit, "sha256:", 7);
    snprintf(dir, sizeof dir, "%s/src/%s", tree, c->name);
    snprintf(series, sizeof series, "%s/patches/%s/series", tree, c->name);
    /* the series' fingerprint: its entries and their contents */
    if (access(series, R_OK) == 0)
        capture(fp, sizeof fp, "cd %s/patches/%s && sed -e 's/#.*//' -e '/^[[:space:]]*$/d' series | xargs cat series | sha256sum | cut -c1-16",
                tree, c->name);
    else
        snprintf(fp, sizeof fp, "none");
    snprintf(want, sizeof want, "%s %s", c->commit, fp);
    {   /* done before with the same pin and series: nothing to do */
        char sp[450];
        FILE *f;
        snprintf(sp, sizeof sp, "%s/.git/autarkeia-sync", dir);
        stamp[0] = 0;
        if ((f = fopen(sp, "r"))) {
            if (fgets(stamp, sizeof stamp, f))
                stamp[strcspn(stamp, "\n")] = 0;
            fclose(f);
        }
        if (!strcmp(stamp, want)) {
            printf("autarkeia-sync: %s: at %s, patches applied\n", c->name, c->ref);
            return;
        }
    }
    /* local work on patched would be thrown away */
    capture(have, sizeof have, "git -C %s rev-list --count base..patched 2>/dev/null", dir);
    if (*stamp && *have) {
        char n[32];
        capture(n, sizeof n, "cd %s/patches/%s 2>/dev/null && sed -e 's/#.*//' -e '/^[[:space:]]*$/d' series | wc -l", tree, c->name);
        if (atoi(have) > atoi(n))
            die("%s: branch patched has %s commits on base, the series %s: export the extra ones (scripts/export-patches.sh) first", c->name, have, n);
    }
    sh("mkdir -p %s/src/.downloads", tree);
    if (tarball) {
        char first[1024], *e, got[128];
        const char *file;
        snprintf(first, sizeof first, "%s", c->url);
        if ((e = strchr(first, ',')))
            *e = 0;
        file = strrchr(first, '/') + 1;
        printf("autarkeia-sync: %s %s: downloading %s\n", c->name, c->ref, file);
        if (sh("cd %s/src/.downloads && { [ -f '%s' ] && [ \"$(sha256sum '%s' | cut -d' ' -f1)\" = %s ] || "
               "for u in $(echo '%s' | tr ',' ' '); do curl -fL --retry 2 -o '%s' \"$u\" && break; rm -f '%s'; false; done; }",
               tree, file, file, c->commit + 7, c->url, file, file))
            die("%s: downloading %s failed (every URL of sources.lock)", c->name, file);
        capture(got, sizeof got, "sha256sum %s/src/.downloads/%s | cut -d' ' -f1", tree, file);
        if (strcmp(got, c->commit + 7))
            die("%s: %s has sha256 %s, sources.lock pins %s", c->name, file, got, c->commit + 7);
        if (sh("rm -rf %s && mkdir -p %s && tar xf %s/src/.downloads/%s -C %s --strip-components=1", dir, dir, tree, file, dir))
            die("%s: unpacking %s failed", c->name, file);
        if (sh("cd %s && git init -q && git add -A -f && " GIT " commit -q -m '%s %s (release tarball, sha256 %s)' && git checkout -q -B base",
               dir, c->name, c->ref, c->commit + 7))
            die("%s: committing the release failed", c->name);
    } else {
        printf("autarkeia-sync: %s: fetching %s (%s)\n", c->name, c->commit, c->ref);
        /* each URL in turn; the one that worked stays as the remote "upstream" */
        if (sh("mkdir -p %s && cd %s && { [ -d .git ] || git init -q; } && ok= && "
               "for u in $(echo '%s' | tr ',' ' '); do echo \"autarkeia-sync:   from $u\"; "
               "{ git remote get-url upstream >/dev/null 2>&1 && git remote set-url upstream \"$u\" || git remote add upstream \"$u\"; } && "
               "git fetch -q --depth 1 upstream %s && ok=1 && break; done; [ -n \"$ok\" ] && " GIT " checkout -q -f -B base FETCH_HEAD",
               dir, dir, c->url, c->commit))
            die("%s: fetching %s failed from every URL of sources.lock", c->name, c->commit);
    }
    /* the patches, on branch patched */
    if (access(series, R_OK) == 0) {
        printf("autarkeia-sync: %s: applying patches/%s/series\n", c->name, c->name);
        if (sh("cd %s && " GIT " checkout -q -B patched base && sed -e 's/#.*//' -e '/^[[:space:]]*$/d' %s | "
               "while read -r p; do " GIT " am -q --keep-cr --whitespace=nowarn %s/patches/%s/$p || { git am --abort; echo \"patch $p does not apply\" >&2; exit 1; }; done",
               dir, series, tree, c->name))
            die("%s: the patch series does not apply", c->name);
    } else
        sh("cd %s && " GIT " checkout -q -B patched base", dir);
    {
        char sp[450];
        FILE *f;
        snprintf(sp, sizeof sp, "%s/.git/autarkeia-sync", dir);
        if ((f = fopen(sp, "w"))) {
            fprintf(f, "%s\n", want);
            fclose(f);
        }
    }
    capture(have, sizeof have, "git -C %s rev-list --count base..patched", dir);
    printf("autarkeia-sync: %s: src/%s on branch patched, %s patches on %s\n", c->name, c->name, have, c->ref);
}

int main(int argc, char **argv)
{
    int pull = 1, all = 0, list = 0, named = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--no-pull")) pull = 0;
        else if (!strcmp(argv[i], "--all")) all = 1;
        else if (!strcmp(argv[i], "--list")) list = 1;
        else if (!strcmp(argv[i], "-C") && i + 1 < argc) snprintf(tree, sizeof tree, "%s", argv[++i]);
        else if (argv[i][0] == '-') {
            printf("usage: autarkeia-sync [-C DIR] [--no-pull] [--all | COMPONENT...] [--list]\n"
                   "  pulls /usr/src/autarkeia, then fetches each component at its pinned commit into\n"
                   "  src/<component> (branch base) and applies its patch series (branch patched);\n"
                   "  default components: tinycc make\n");
            return strcmp(argv[i], "-h") && strcmp(argv[i], "--help") ? 2 : 0;
        } else
            named++;
    }
    if (access(tree, W_OK) != 0)
        die("%s is not writable: run it as root (su)", tree);
    if (pull && !list) {
        printf("autarkeia-sync: pulling %s\n", tree);
        if (sh("git -C %s pull -q --ff-only", tree))
            die("git pull in %s failed (local commits? the network?)", tree);
    }
    read_lock();
    if (list) {
        for (int i = 0; i < ncomps; i++) {
            char d[400];
            snprintf(d, sizeof d, "%s/src/%s/.git", tree, comps[i].name);
            printf("  %-18s %-10s %s\n", comps[i].name, comps[i].ref, access(d, F_OK) == 0 ? "in src/" : "-");
        }
        return 0;
    }
    if (all)
        for (int i = 0; i < ncomps; i++)
            sync_comp(&comps[i]);
    else if (named) {
        for (int i = 1; i < argc; i++) {
            struct comp *c;
            if (argv[i][0] == '-') { if (!strcmp(argv[i], "-C")) i++; continue; }
            if (!(c = comp_named(argv[i])))
                die("no component %s in sources.lock (--list shows them)", argv[i]);
            sync_comp(c);
        }
    } else {
        sync_comp(comp_named("tinycc") ? comp_named("tinycc") : (die("no tinycc in sources.lock"), NULL));
        if (comp_named("make"))
            sync_comp(comp_named("make"));
    }
    return 0;
}
