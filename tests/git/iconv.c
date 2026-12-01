/* SPDX-License-Identifier: BSD-2-Clause */
/* iconv -f FROM -t TO [file]: musl's iconv(3) as a command, for git's test suite (its
   encoding tests make their expected files with the iconv command; the host's is glibc's) */
#include <stdio.h>
#include <string.h>
#include <iconv.h>
#include <errno.h>
static char buf[1 << 20], out[1 << 22];
int main(int argc, char **argv)
{
    const char *from = "UTF-8", *to = "UTF-8"; int i; FILE *in = stdin; size_t n;
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-f") && i + 1 < argc) from = argv[++i];
        else if (!strcmp(argv[i], "-t") && i + 1 < argc) to = argv[++i];
        else if (!strncmp(argv[i], "--from-code=", 12)) from = argv[i] + 12;
        else if (!strncmp(argv[i], "--to-code=", 10)) to = argv[i] + 10;
        else if (!(in = fopen(argv[i], "rb"))) return perror(argv[i]), 1;
    }
    iconv_t cd = iconv_open(to, from);
    if (cd == (iconv_t)-1) return fprintf(stderr, "iconv: %s to %s unsupported\n", from, to), 1;
    n = fread(buf, 1, sizeof buf, in);
    char *ip = buf, *op = out; size_t il = n, ol = sizeof out;
    if (iconv(cd, &ip, &il, &op, &ol) == (size_t)-1) return fprintf(stderr, "iconv: %s\n", strerror(errno)), 1;
    iconv(cd, NULL, NULL, &op, &ol);
    fwrite(out, 1, sizeof out - ol, stdout);
    return 0;
}
/* build: build/<arch>/musl-tcc -o build/test-tools/bin/iconv tests/git/iconv.c, then run git's
   t/ with build/test-tools/bin first on PATH */
