#!/bin/sh
# SPDX-License-Identifier: BSD-2-Clause
# clean.sh - free disk space: shows what the builds left (each piece with its size, what it
# holds and what it takes to get it back) and removes what you choose.  On a terminal it
# offers a numbered menu; the same choices are names for unattended use.
#
# Usage: ./clean.sh                      the menu (on a terminal)
#        ./clean.sh --list               what there is to clean, with sizes, and exit
#        ./clean.sh [--dry-run] [--yes] ITEM...
#   ITEM  one of the names --list shows:
#     build-ARCH   build/ARCH: the build trees and logs of that architecture (kernel objects,
#                  every component's build directory, the tld and kcc tools built for it)
#     out-ARCH     out/ARCH: its results (bzImage, the initramfs images, the ISO, the tcc
#                  tarball); a build puts them back, quickly while build/ARCH is still there
#     build-extra  everything else under build/ (test setups, QEMU's temporary files)
#     host-tcc     the host tcc built in src/tinycc (tcc, i386-tcc, objects); the next build
#                  compiles it again first (about a minute); the sources stay
#     downloads    src/.downloads, the cache of the release tarballs; fetch.sh downloads them
#                  again when a tree has to be unpacked anew
#     sources      every fetched tree src/NAME (git clones and unpacked tarballs, the host
#                  tcc with them); scripts/fetch.sh + scripts/patch.sh recreate them, which
#                  ./build.sh does by itself: a download of several GB
#     tld-binaries the binaries "make -C tools/tld" leaves in tools/tld
#     test-disk    disks/testdisk.img, run.sh's permanent test disk with what the guests wrote
#                  on it; run.sh makes an empty one at the next boot.  Only when named or
#                  picked by its number: it is meant to be reused
#     all          everything above except the test disk
#   --dry-run  show what would be removed and how much that frees; remove nothing
#   --yes      do not ask before removing (needed when stdin is not a terminal)
#   -h, --help this text
# The sources are refused, removing nothing, while a tree in src/ holds work that exists
# nowhere else: uncommitted changes, a stash, commits on 'patched' that patches/NAME/series
# does not list yet (scripts/export-patches.sh NAME), or another branch with its own commits.
# Nothing is removed while a build (scripts/build.sh) is running.  Only build/, out/, src/,
# tools/tld's binaries and the test disk are ever touched: the repository's own files stay.
set -e
ROOT=$(cd "$(dirname "$0")" && pwd)
. "$ROOT/scripts/lib.sh"

list= dry= yes=
while [ $# -gt 0 ]; do
    case $1 in
        -h|--help) usage;;
        --list|-l) list=1; shift;;
        --dry-run|-n) dry=1; shift;;
        --yes|-y) yes=1; shift;;
        -*) usage 2;;
        *) break;;
    esac
done
need_reset; need_tool du:coreutils numfmt:coreutils git; need_done

human() { numfmt --to=iec --suffix=B --format=%.1f "$1"; }
# count N WORD [PLURAL]: "1 file", "3 files"
count() { if [ "$1" = 1 ]; then echo "1 $2"; else echo "$1 ${3:-$2s}"; fi; }
# bytes PATH...: the disk space the paths take together (each inode once; allocated blocks, so a
# sparse file such as the test disk counts what is written in it, not its apparent size)
bytes() { [ $# -gt 0 ] || { echo 0; return; }; du -sc -B1 "$@" 2>/dev/null | tail -n 1 | cut -f1; }

# ---- what there is ---------------------------------------------------------------------
# Each item: its name, its paths (ITEM_PATHS_<name>), a description, how it comes back.
ITEMS=
add_item() { # add_item NAME "DESCRIPTION" "HOW IT COMES BACK" PATH...
    n=$1; d=$2; r=$3; shift 3
    for p; do shift; [ ! -e "$p" ] && [ ! -L "$p" ] || set -- "$@" "$p"; done
    [ $# -gt 0 ] || return 0
    v=$(echo "$n" | tr -c 'A-Za-z0-9_\n' _)
    eval "ITEM_PATHS_$v=\$*; ITEM_DESC_$v=\$d; ITEM_BACK_$v=\$r; ITEM_SIZE_$v=\$(bytes \"\$@\")"
    ITEMS="$ITEMS $n"
}
item_get() { v=$(echo "$1" | tr -c 'A-Za-z0-9_\n' _); eval "echo \"\$ITEM_$2_$v\""; }
is_arch() { case $1 in x86_64|i386|arm64) return 0;; esac; return 1; }
# largest SIZE-sorted entries of a directory: "name size, name size, ..."
largest() { du -sb "$1"/* "$1"/.[!.]* 2>/dev/null | sort -rn | head -n "$2" \
    | while read -r b p; do printf '%s %s, ' "${p##*/}" "$(human "$b")"; done | sed 's/, $//'; }

collect() {
    ITEMS=
    for d in "$BUILD"/*/; do
        [ -d "$d" ] || continue; a=$(basename "$d"); is_arch "$a" || continue
        add_item "build-$a" "build/$a: the build trees and logs of $a (largest: $(largest "$BUILD/$a" 3))" \
            "./build.sh --arch $a: a full build again (tens of minutes)" "$BUILD/$a"
    done
    for d in "$OUT"/*/; do
        [ -d "$d" ] || continue; a=$(basename "$d")
        add_item "out-$a" "out/$a: the results of $a, $(count "$(ls "$OUT/$a" | wc -l)" file) ($(largest "$OUT/$a" 2))" \
            "./build.sh --arch $a --output iso (minutes while build/$a stays, a full build without it)" "$OUT/$a"
    done
    set --
    for d in "$BUILD"/* "$BUILD"/.[!.]*; do
        [ -e "$d" ] || continue; is_arch "$(basename "$d")" && continue; set -- "$@" "$d"
    done
    [ $# = 0 ] || add_item build-extra "the rest of build/, $(count $# entry entries) (largest: $(du -sb "$@" | sort -rn | head -n 3 | while read -r b p; do printf '%s %s, ' "${p##*/}" "$(human "$b")"; done | sed 's/, $//'))" \
        "not made by ./build.sh: test setups and temporary files, made again by the tests that use them" "$@"
    if [ -d "$SRC/tinycc/.git" ]; then
        set -- $(git -C "$SRC/tinycc" clean -ndX 2>/dev/null | sed -n 's|^Would remove ||p' | sed "s|^|$SRC/tinycc/|")
        add_item host-tcc "the host tcc built in src/tinycc: tcc, i386-tcc, libtcc1 and the objects ($(count $# file))" \
            "the next ./build.sh compiles it again first (about a minute)" "$@"
    fi
    add_item downloads "src/.downloads: the cache of the release tarballs ($(count "$(ls "$SRC/.downloads" 2>/dev/null | wc -l)" file))" \
        "scripts/fetch.sh downloads them again when a tree has to be unpacked anew" "$SRC/.downloads"
    set --
    for n in $(lock_names); do [ ! -e "$SRC/$n" ] || set -- "$@" "$SRC/$n"; done
    [ $# = 0 ] || add_item sources "src/: the fetched sources, $(count $# tree) (largest: $(du -sb "$@" | sort -rn | head -n 3 | while read -r b p; do printf '%s %s, ' "${p##*/}" "$(human "$b")"; done | sed 's/, $//')); the host tcc goes with them" \
        "./build.sh fetches and patches them again by itself: a download of several GB" "$@"
    set --
    for t in $TLD_INTREE; do [ ! -e "$ROOT/tools/tld/$t" ] && [ ! -L "$ROOT/tools/tld/$t" ] || set -- "$@" "$ROOT/tools/tld/$t"; done
    add_item tld-binaries "tools/tld: the binaries of a make there ($*)" "make -C tools/tld (seconds)" "$@"
    # last: the test disk, which "all" leaves alone (sparse: its size on the host is what the
    # guests wrote, its apparent size what run.sh made)
    if [ -f "$ROOT/disks/testdisk.img" ]; then
        add_item test-disk "disks/testdisk.img: run.sh's permanent test disk, $(human "$(stat -c %s "$ROOT/disks/testdisk.img")") sparse, with what the guests wrote on it (not in \"all\")" \
            "run.sh makes an empty one at the next boot (TESTDISK_SIZE, default 10G); its files are gone" "$ROOT/disks/testdisk.img"
    fi
}

# the items "all" stands for: every one but the test disk
all_items() { for it in $ITEMS; do [ "$it" = test-disk ] || printf '%s ' "$it"; done; }

# has NAME ITEM...: NAME is one of the ITEMs
has() { _n=$1; shift; case " $* " in *" $_n "*) return 0;; esac; return 1; }

# the paths of a selection, without those an item also selected already contains
selection_paths() {
    for it in "$@"; do
        [ "$it" = host-tcc ] && has sources "$@" && continue      # inside src/tinycc
        item_get "$it" PATHS
    done
}

show_item() { # show_item N NAME
    printf '  %2s) %-13s %8s  %s\n' "$1" "$2" "$(human "$(item_get "$2" SIZE)")" "$(item_get "$2" DESC)"
    printf '      %-13s %8s  back: %s\n' "" "" "$(item_get "$2" BACK)"
}

print_list() {
    if [ -z "$ITEMS" ]; then echo "Nothing to clean: no build/, out/ or src/ contents, no tld binaries, no test disk."; return; fi
    echo "What there is to clean in $ROOT:"
    i=0; for it in $ITEMS; do i=$((i + 1)); show_item "$i" "$it"; done
    printf '  %2s) %-13s %8s  everything above%s\n' a all "$(human "$(bytes $(selection_paths $(all_items)))")" \
        "$(has test-disk $ITEMS && echo ' except the test disk')"
    echo "Free on this file system: $(df -h --output=avail "$ROOT" | tail -n 1 | tr -d ' ')"
}

# ---- removing --------------------------------------------------------------------------
building() { pgrep -f "$ROOT/scripts/(build|parallel)\\.sh" >/dev/null 2>&1; }

remove_selection() {
    building && die "a build is running (scripts/build.sh): let it finish or stop it first"
    if has sources "$@"; then src_trees_check; fi
    total=$(bytes $(selection_paths "$@"))
    echo "Selected:"
    for it in "$@"; do printf '   %8s  %s\n' "$(human "$(item_get "$it" SIZE)")" "$it"; done
    ! has test-disk "$@" || echo "   (test-disk: the files the guests wrote on disks/testdisk.img are lost)"
    echo "   $(human "$total") in all"
    if [ -n "$dry" ]; then echo "Dry run: nothing was removed."; return 0; fi
    if [ -z "$yes" ]; then
        [ -t 0 ] || die "not a terminal: give --yes to remove without asking"
        printf 'Remove them? [y/N] '; read -r a </dev/tty || exit 1
        case $a in y|Y|yes) ;; *) echo "Nothing was removed."; return 0;; esac
    fi
    for it in "$@"; do
        case $it in
            host-tcc) has sources "$@" && continue
                      git -C "$SRC/tinycc" clean -fdXq ;;    # the ignored build products only
            *) rm -rf $(item_get "$it" PATHS) ;;
        esac
        echo "   removed $it"
    done
    rmdir "$BUILD" "$OUT" "$SRC" "$ROOT/disks" 2>/dev/null || true   # the parents, when emptied
    echo "$(human "$total") freed; free now: $(df -h --output=avail "$ROOT" | tail -n 1 | tr -d ' ')"
}

# names -> the items they stand for (all = every item); dies on an unknown name
resolve() {
    out=
    for w; do
        if [ "$w" = all ]; then out="$out $(all_items)"; continue; fi
        case " $ITEMS " in *" $w "*) out="$out $w";; *) die "nothing to clean under the name '$w' (./clean.sh --list shows what there is)";; esac
    done
    # each once, in menu order
    for it in $ITEMS; do case " $out " in *" $it "*) printf '%s ' "$it";; esac; done
}

collect
if [ -n "$list" ]; then print_list; exit 0; fi
if [ $# -gt 0 ]; then sel=$(resolve "$@") || exit 1; remove_selection $sel; exit 0; fi
[ -t 0 ] && [ -t 1 ] || usage 2
[ -n "$ITEMS" ] || { print_list; exit 0; }

# ---- the menu --------------------------------------------------------------------------
while :; do
    print_list
    printf 'Clean which? Numbers separated by spaces (ranges like 1-3), a = all, Enter = quit: '
    read -r ans </dev/tty || exit 1
    [ -n "$ans" ] || { echo "Nothing was removed."; exit 0; }
    sel= bad=
    n=$(echo $ITEMS | wc -w)
    for w in $ans; do
        case $w in
            a|all) sel="$(all_items)";;
            q|quit) echo "Nothing was removed."; exit 0;;
            *-*) lo=${w%-*}; hi=${w#*-}
                 case $lo$hi in *[!0-9]*|'') bad="$bad $w"; continue;; esac
                 [ "$lo" -ge 1 ] && [ "$hi" -le "$n" ] && [ "$lo" -le "$hi" ] || { bad="$bad $w"; continue; }
                 k=$lo; while [ "$k" -le "$hi" ]; do sel="$sel $(echo $ITEMS | cut -d' ' -f"$k")"; k=$((k + 1)); done;;
            *[!0-9]*) bad="$bad $w";;
            *) [ "$w" -ge 1 ] && [ "$w" -le "$n" ] || { bad="$bad $w"; continue; }
               sel="$sel $(echo $ITEMS | cut -d' ' -f"$w")";;
        esac
    done
    if [ -n "$bad" ]; then echo "  not a choice:$bad" >&2; echo; continue; fi
    sel=$(resolve $sel) || exit 1
    remove_selection $sel
    exit 0
done
