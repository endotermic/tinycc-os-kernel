#!/bin/bash
# upstream-check.sh: check the commits of a tinycc branch meant for upstream.
#
# usage: scripts/upstream-check.sh <tinycc worktree> [<base>]   (base: upstream/mob)
#
# For every commit base..HEAD, in a scratch worktree:
#  1. tcc builds without new gcc warnings, and i386-tcc builds;
#  2. "make test" passes;
#  3. the tests2 cases the commit adds or changes fail with the commit's
#     non-test changes reverted (so the test really tests the fix).
#     tests/pp cases count too.
# A commit that changes no tests2 or tests/pp case is reported as "no test".
#
# With I386CC set to a compiler wrapper for i386-tcc (scripts/i386-musl-cc.sh),
# the tests2 cases with "i386" in their name are run with it instead: they must
# pass, and fail with the commit's non-test changes reverted.
set -u
src=$(cd "${1:?tinycc worktree}" && pwd)
base=${2:-upstream/mob}
tmp=${TMPDIR:-/tmp}/upstream-check.$$
log=$tmp.log
trap 'git -C "$src" worktree remove --force "$tmp" >/dev/null 2>&1; rm -f "$log"' EXIT

git -C "$src" worktree add -q --detach "$tmp" "$base" || exit 1
cd "$tmp" && ./configure >/dev/null || exit 1
warnings() { make -j2 tcc 2>&1 >/dev/null | grep -c 'warning:'; }
i386cc=${I386CC:-}
i386test() {
    TCCDIR=$tmp make -C tests/tests2 TCC="$i386cc" ARCH=i386 \
        'T2=$1 -o $*.exe && ./$*.exe' "$1.test" >/dev/null 2>&1
}
is_i386() { [ -n "$i386cc" ] && case $1 in *i386*) true;; *) false;; esac; }
make -j2 tcc >/dev/null 2>&1
w0=$(touch tcc.c && warnings)
fail=0
for c in $(git -C "$src" rev-list --reverse "$base..HEAD"); do
    git checkout -q "$c"
    subj=$(git log -1 --format=%s "$c")
    r=""
    w=$(touch tcc.c && warnings)
    [ "$w" -gt "$w0" ] && r="$r warnings+$((w - w0))"
    make -j2 >/dev/null 2>&1 || r="$r BUILD"
    make -j2 cross-i386 >/dev/null 2>&1 || r="$r i386-BUILD"
    timeout 900 make test >"$log" 2>&1 || r="$r TEST($(grep -m1 -E 'Error|FAIL|differ' "$log"))"
    # a tests/pp failure does not stop make: it leaves N.output behind
    pptests=$(git diff --name-only "$c^" "$c" -- 'tests/pp/*' |
            sed -n 's,tests/pp/\([0-9]*\)\..*,\1,p' | sort -u)
    for t in $pptests; do
        [ -e tests/pp/$t.output ] && r="$r pp/$t-FAILS"
    done
    tests=$(git diff --name-only "$c^" "$c" -- 'tests/tests2/*.c' 'tests/tests2/*.expect' |
            sed -n 's,.*/\([0-9]*_[^.]*\)\..*,\1,p' | sort -u)
    for t in $tests; do
        is_i386 $t && { i386test $t || r="$r $t-i386-FAILS"; }
    done
    if [ -z "$tests$pptests" ]; then
        r="$r no-test"
    else
        code=$(git diff --name-only "$c^" "$c" -- . ':!tests')
        if [ -n "$code" ]; then
            git checkout -q "$c^" -- $code
            make -j2 tcc >/dev/null 2>&1
            [ -n "$i386cc" ] && make -j2 cross-i386 >/dev/null 2>&1
            for t in $tests; do
                if is_i386 $t; then
                    i386test $t && r="$r $t-passes-without-fix(i386)"
                else
                    make -C tests/tests2 "$t.test" >/dev/null 2>&1 && r="$r $t-passes-without-fix"
                fi
            done
            for t in $pptests; do
                rm -f tests/pp/$t.output
                make -C tests/pp "$t.test" >/dev/null 2>&1
                [ -e tests/pp/$t.output ] || r="$r pp/$t-passes-without-fix"
                rm -f tests/pp/$t.output
            done
            git checkout -q "$c" -- $code
            make -j2 tcc >/dev/null 2>&1
            [ -n "$i386cc" ] && make -j2 cross-i386 >/dev/null 2>&1
        fi
    fi
    [ -n "$r" ] && fail=1
    printf '%s %-60.60s %s\n' "$(git rev-parse --short "$c")" "$subj" "${r:- ok}"
done
exit $fail
