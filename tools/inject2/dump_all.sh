#!/bin/bash
# usage: dump_all.sh <outdir> [mods...]   (run from the TRX repo root)
W=${DUMP_WORK:-/tmp/trx-dumps}
S=${DUMP_GEN:-tools/inject2}
out=$1; shift; mkdir -p "$W"
mods=${@:-tr1 tr1-ub tr2 tr2-gm tr3 tr3-la tr4}
for mod in $mods; do
  mkdir -p $out/$mod
  for n in $(seq 0 45); do
    f=$W/r-$mod-$n.txt; [ -f $f ] || sh $S/gen_replay.sh $mod $n > $f
    rm -f $out/$mod/.new; mkdir -p $out/$mod/.tmp$n
    TRX_DUMP_LEVEL=$out/$mod/.tmp$n timeout 120 ./test/trx/TRX --test-replay $f --headless > $out/$mod/log-$n.txt 2>&1
    if ls $out/$mod/.tmp$n/*.txt >/dev/null 2>&1; then
      for t in $out/$mod/.tmp$n/*.txt; do mv $t $out/$mod/$(basename $t .txt)--$n.txt; done
    fi
    rmdir $out/$mod/.tmp$n
    if [ ! -e $out/$mod/*--$n.txt ] 2>/dev/null && [ $n -gt 1 ]; then rm -f $out/$mod/log-$n.txt; break; fi
  done
done
