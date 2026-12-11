#!/usr/bin/tcc -run
/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * /usr/sbin/getty-login of the busybox image: the login program of the gettys (getty -l, see
 * userland/busybox-init.c), a C script.  getty runs it as "getty-login -- NAME"; it runs
 * busybox's login with -p in front, which keeps the environment: the PATH and the nnn
 * variables /init set, the TERM getty set.  Without -p, login clears the environment and
 * gives a user PATH=/bin:/usr/bin: poweroff, reboot and halt (in /sbin, every user's through
 * /etc/busybox.conf) were not found after a login on tty2-tty4 or on an installed system,
 * nor after su there, which keeps the caller's PATH.  The live console's own shell (login -p
 * -f) and the xdm session (xdm-config: userPath) had the sbin directories already.
 */
#include <stdio.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    char *av[8] = { "login", "-p" };
    int n = 2;

    for (int i = 1; i < argc && n < 7; i++)
        av[n++] = argv[i];
    av[n] = NULL;
    execv("/bin/login", av);
    perror("getty-login: /bin/login");
    return 1;
}
