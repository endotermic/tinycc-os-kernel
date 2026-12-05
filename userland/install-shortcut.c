#!/usr/bin/tcc -run
/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * "Install Autarkeia OS" on the live system's desktop: the shortcut to the hard disk installer
 * (docs/INSTALLER.md).  /init copies this C script into each live account's ~/Desktop at boot
 * (gen_init_cpio's lists cannot name a file with spaces); xfiles shows it with the system's
 * logo (the "autarkeia" icon, /etc/X11/Xresources), and a double click runs it through
 * xdg-open in a terminal window, which stays open until Enter.  It runs the installer as root:
 * su asks no password on the live system.  An installed system has no such shortcut.
 */
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    printf("Autarkeia OS: the hard disk installer (as root)\n\n");
    fflush(stdout);
    execlp("su", "su", "-c", "/usr/sbin/autarkeia-install", "root", (char *)NULL);
    perror("su");
    return 127;
}
