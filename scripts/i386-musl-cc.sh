#!/bin/sh
# i386-musl-cc.sh: the i386-tcc of $TCCDIR, linking static programs against
# the i386 musl of this project (build/i386/musl/install), so that i386
# binaries run on an x86_64 host without an i386 libc.
# Used by upstream-check.sh (I386CC).
T=${TCCDIR:?}; M=${MUSL_I386:-$(cd "$(dirname "$0")/.." && pwd)/build/i386/musl/install}
link=1
for a; do case $a in -c|-E|-S) link=;; esac; done
if [ -n "$link" ]; then
  exec $T/i386-tcc -B$T -nostdinc -I$T/include -I$M/include -nostdlib -static \
    $M/lib/crt1.o $M/lib/crti.o "$@" $M/lib/libc.a $T/i386-libtcc1.a $M/lib/crtn.o
else
  exec $T/i386-tcc -B$T -nostdinc -I$T/include -I$M/include "$@"
fi
