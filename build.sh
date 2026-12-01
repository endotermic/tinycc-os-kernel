#!/bin/sh
# SPDX-License-Identifier: BSD-2-Clause
# build.sh - fetch the pinned sources, apply the patches, build and put the results in
# out/<arch>/.  Without arguments on a terminal it asks what to build, the target and the
# output; the same choices are available as options for unattended use.
#
# Usage: ./build.sh [--build tcc|distro] [--arch ARCH] [--output initrd|iso|all] [--selfhost] [--jobs N] [--parallel=N | --serial] [--run] [--test]
#        ./build.sh --clean [--arch ARCH] [--dry-run]  |  ./build.sh --clean-all [--dry-run]
#   --build   tcc: only the patched Tiny C Compiler, installed into a staging tree and packed
#                  as out/<arch>/tcc-<version>-<arch>-linux.tar.gz (extract with tar xzf ... -C /)
#             distro: the kernel and the userland built with that compiler (default)
#   --arch    x86_64 (default), i386 (the 32-bit x86 kernel), arm64 (not available, see the table below)
#   --output  initrd: kernel + initramfs images (default); iso: the same plus the bootable ISO;
#             all: the same as iso
#   --selfhost  also the self-hosting image (initramfs-selfhost.cpio, and its ISO menu entries):
#             the sources and the toolchain to rebuild the kernel and tcc inside the guest
#             (./run.sh --selfhost; scripts/selfhost-test.sh); downloads GNU make's tarball too
#   --jobs    parallel jobs (default: JOBS from the environment, else nproc)
#   --parallel[=N]  distro (the default): fetch, patch and build as one dependency graph
#             (scripts/parallel.sh): every component downloads at the same time, the host tcc
#             and musl build while linux is still downloading, the kernel builds next to the
#             userland, and each library of the X stack is a step of its own; up to N jobs at
#             once (default: --jobs), shared through one make jobserver by the steps and their
#             own makes (a step running configure takes one, the kernel's make what is free);
#             the output is prefixed [step] and shows milestones instead of per-step bars
#   --serial  distro: one step after the other (fetch everything, patch, then each build step),
#             with the per-step progress bars
#   --test    run tinycc's test suite after building it
#   --run     boot the result in QEMU when done (./run.sh; distro only)
#   On a terminal the bottom row shows the overall progress (steps weighted by their times on
#   the last run, build/<arch>/step-times); PROGRESS=0 turns it and the per-step bars off.
#   --clean   remove everything a build made or fetched and exit: the build trees and logs
#             (build/), the results (out/), the downloads (the git clones and tarballs in src/,
#             with the host tcc built in src/tinycc) and tools/tld's in-tree binaries; the
#             next build fetches everything again.  It refuses, removing nothing, while a tree
#             in src/ has work that is not exported to patches/ yet (uncommitted changes, a
#             stash, unexported commits).  --clean --arch ARCH: only that architecture's
#             build/<arch>/ and out/<arch>/ (src/ stays).  --clean-all: the same as --clean.
#             Both print what goes with its size; --dry-run (-n) prints that and removes nothing
#   -h, --help  this text
#
# Target status:
#   x86_64  works: the tcc-built kernel boots the tcc-built busybox and tcc in QEMU
#   i386    works: the 32-bit kernel (ARCH=i386, kernels/linux/i386.config) compiled by the
#           i386-tcc cross compiler, musl/busybox/tcc for i386, boots in qemu-system-i386
#   arm64   not available: tcc's arm64 backend has no inline assembler good enough for the
#           kernel; nothing has been attempted (also needs aarch64 binutils and qemu-system-aarch64)
set -e
ROOT=$(cd "$(dirname "$0")" && pwd)
. "$ROOT/scripts/lib.sh"
build= arch= output= run= test= selfhost= clean= dry= parallel=0 jobs=${JOBS:-$(nproc)}
while [ $# -gt 0 ]; do
    case $1 in
        --build) build=$2; shift 2;; --build=*) build=${1#*=}; shift;;
        --arch) arch=$2; shift 2;; --arch=*) arch=${1#*=}; shift;;
        --output) output=$2; shift 2;; --output=*) output=${1#*=}; shift;;
        --jobs) jobs=$2; shift 2;; --jobs=*) jobs=${1#*=}; shift;;
        --parallel) parallel=0; shift;; --parallel=*) parallel=${1#*=}; shift;; --serial) parallel=; shift;;
        --run) run=1; shift;; --test) test=1; shift;; --selfhost) selfhost=1; shift;;
        --clean) clean=clean; shift;; --clean-all) clean=clean-all; shift;; --dry-run|-n) dry=1; shift;;
        -h|--help) usage;;
        *) echo "unknown option: $1" >&2; usage 2;;
    esac
done
# ask VAR "prompt" default choices...: a numbered menu; each choice is "key: description" or
# "key (note)", the key is what VAR gets.  The answer is a number (Enter = the default's), or a
# key; anything else is asked again.
key() { k=${1%%:*}; echo "${k%% *}"; }
ask() {
    v=$1; p=$2; d=$3; shift 3
    while :; do
        echo "$p"; i=0; dn=
        for c; do i=$((i + 1)); [ "$(key "$c")" != "$d" ] || { dn=$i; c="$c  (default)"; }; echo "  $i) $c"; done
        printf '  1-%s [%s]: ' "$i" "$dn"; read -r a </dev/tty
        [ -n "$a" ] || a=$dn
        case $a in
            *[!0-9]*|'') for c; do [ "$(key "$c")" != "$a" ] || { eval "$v=\$a"; return 0; }; done;;
            *) if [ "$a" -ge 1 ] && [ "$a" -le $# ]; then eval "a=\${$a}"; eval "$v=\$(key \"\$a\")"; return 0; fi;;
        esac
        echo "  '$a' is not one of the choices" >&2
    done
}
arch_given=$arch     # --clean: with --arch only that architecture, without it everything
[ -z "$dry" ] || [ -n "$clean" ] || die "--dry-run goes with --clean or --clean-all"
if [ -t 0 ] && [ -t 1 ] && [ -z "$clean" ]; then
    [ -n "$build" ] || ask build "What to build:" distro "tcc: only the patched Tiny C Compiler, as a tar.gz archive" "distro: the kernel and userland built with it"
    if [ "$build" = distro ]; then
        [ -n "$arch" ] || ask arch "Target architecture:" x86_64 "x86_64 (works)" "i386 (works: the 32-bit kernel)" "arm64 (not available)"
        [ -n "$output" ] || ask output "Output:" initrd "initrd: kernel + initramfs images (boot with ./run.sh)" "iso: the same plus a bootable BIOS/UEFI ISO" "all: both"
    fi
fi
build=${build:-distro}; arch=${arch:-x86_64}; output=${output:-initrd}
case $build in tcc|distro) ;; *) die "unknown build '$build' (tcc, distro)";; esac
case $arch in
    x86_64|i386) ;;
    arm64) sed -n "/^#   $arch /,/^#   [a-z]\|^set -e/p" "$0" | sed '$d' | cut -c3- >&2; die "arch $arch is not supported yet";;
    *) die "unknown arch '$arch' (x86_64, i386, arm64)";;
esac
case $output in initrd|iso|all) ;; *) die "unknown output '$output' (initrd, iso, all)";; esac
if [ -n "$clean" ]; then
    # --clean alone is the whole clean (clean-all); with --arch, that architecture's trees
    [ "$clean" = clean ] && [ -z "$arch_given" ] && clean=clean-all
    DRY_RUN=${dry:-0} ARCH=$arch exec "$ROOT/scripts/build.sh" "$clean"
fi
# the host check: everything the chosen build needs, named at once (scripts/lib.sh)
need_reset
need_tool git make gcc tar
if [ "$build" != tcc ]; then
    need_build_tools
    [ -z "$selfhost" ] || need_download_tool
    case $output in iso|all) need_iso_tools;; esac
    [ -z "$run" ] || need_qemu "$arch"
fi
need_done
export ARCH=$arch JOBS=$jobs
if [ "$build" = tcc ]; then
    msg "Autarkeia OS: the patched tcc only ($arch), $jobs jobs"
    overall_begin "$BUILD/$arch/step-times" fetch patch host-tcc ${test:+tcc-test} tcc-archive
    overall_step fetch; "$ROOT/scripts/fetch.sh" tinycc
    overall_step patch; "$ROOT/scripts/patch.sh" tinycc
    "$ROOT/scripts/build.sh" host-tcc
    [ -z "$test" ] || "$ROOT/scripts/build.sh" tcc-test
    "$ROOT/scripts/build.sh" tcc-archive
    overall_end 0; trap - EXIT INT TERM HUP
    echo
    msg "done: $OUT/$arch"
    ls -l "$OUT/$arch"/*.tar.gz | awk '{print "   " $5 "\t" $9}'
    echo "   install: sudo tar xzf $OUT/$arch/tcc-*.tar.gz -C /      (puts tcc under /usr/local)"
    exit 0
fi
case $parallel in ''|0) ;; [1-9]|[1-9][0-9]|[1-9][0-9][0-9]) ;; *) die "--parallel=N needs a number from 1 to 999";; esac
[ "$parallel" != 0 ] || parallel=$jobs
msg "Autarkeia OS: distro, arch $arch, output $output${selfhost:+ + self-hosting image}${parallel:+, one dependency graph with up to $parallel jobs at once}${parallel:-, $jobs jobs}"
steps="tld libelf kernel musl kernel-headers busybox ncurses nnn libressl zlib libpng xlibs tinyx xdm jwm mlterm xfiles xedit wallpapers links curl netsurf e2fsprogs git tig libnl wifi firmware guest-tcc initramfs"
iso=; case $output in iso|all) iso=iso;; esac
if [ -n "$parallel" ]; then
    # the bar's plan: the graph's own steps (the X libraries one by one)
    overall_begin "$BUILD/$arch/step-times" fetch patch $("$ROOT/scripts/parallel.sh" --list ${test:+--test} ${selfhost:+--selfhost} ${iso:+--iso})
else
    overall_begin "$BUILD/$arch/step-times" fetch patch host-tcc ${test:+tcc-test} $steps ${selfhost:+selfhost} $iso
fi
if [ -n "$parallel" ]; then
    [ -z "${OVERALL_STATE:-}" ] || echo "P - 0" >> "$OVERALL_STATE"
    "$ROOT/scripts/parallel.sh" -j "$parallel" ${test:+--test} ${selfhost:+--selfhost} ${iso:+--iso}
else
overall_step fetch; "$ROOT/scripts/fetch.sh"
overall_step patch; "$ROOT/scripts/patch.sh"
"$ROOT/scripts/build.sh" host-tcc
[ -z "$test" ] || "$ROOT/scripts/build.sh" tcc-test
"$ROOT/scripts/build.sh" $steps
[ -z "$selfhost" ] || "$ROOT/scripts/build.sh" selfhost
[ -z "$iso" ] || "$ROOT/scripts/build.sh" iso
fi
overall_end 0; trap - EXIT INT TERM HUP
echo
msg "done: $OUT/$arch"
ls -l "$OUT/$arch" | awk 'NR > 1 {print "   " $5 "\t" $9}'
# how to boot it: run.sh alone offers a menu of everything built; the direct lines name the
# architecture, so that they can be pasted as they are whatever else is built
hint() { printf '   %-6s %-34s %s\n' "$1" "$2" "$3"; }
hint "boot:" "./run.sh" "a menu of everything built (--list prints it), or directly:"
hint "" "./run.sh --arch $arch" "the busybox shell with tcc; /init is a C script tcc runs ('exit' ends QEMU)"
hint "" "./run.sh --arch $arch --nolibc" "the libc-free init, a static binary: banner, reboot"
case $output in iso|all) hint "" "./run.sh --arch $arch --iso" "the ISO on SeaBIOS (--efi: on OVMF); its default entry is the graphical mode";; esac
hint "" "./run.sh --arch $arch --xdm" "the graphical login: xdm's greeter on TinyX's X server (accounts ada/lovelace, grace/hopper, dennis/ritchie), JWM with links and the mlterm terminal as the session"
hint "" "./run.sh --arch $arch --startx" "the graphical mode without a login: the X server with the JWM window manager, the links browser and the mlterm terminal (startx in a shell does the same)"
[ -z "$selfhost" ] || hint "" "./run.sh --arch $arch --selfhost" "the self-hosting image, 1.5 GB (inside: build-kernel, send-file: C scripts tcc runs)"
[ -z "$run" ] || exec "$ROOT/run.sh" --arch "$arch"
