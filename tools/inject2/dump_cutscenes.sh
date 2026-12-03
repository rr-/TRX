#!/bin/bash
# usage: dump_cutscenes.sh <outdir> [mods...]   (run from the TRX repo root)
# Dumps the title level and every cutscene level of each mod set.
W=${DUMP_WORK:-/tmp/trx-dumps}
S=${DUMP_GEN:-tools/inject2}
out=$1; shift; mkdir -p "$W"
mods=${@:-tr1 tr1-ub tr2 tr2-gm tr3 tr3-la tr4}
for mod in $mods; do
  mkdir -p $out/$mod
  for n in $(seq 0 30); do
    f=$W/c-$mod-$n.txt; sh $S/gen_replay_cut.sh $mod $n > $f
    tmp=$out/$mod/.tmp$n; rm -rf $tmp; mkdir -p $tmp
    TRX_DUMP_LEVEL=$tmp timeout 120 ./test/trx/TRX --test-replay $f --headless > $out/$mod/log-c$n.txt 2>&1
    got=0
    for t in $tmp/*.txt; do
      [ -e "$t" ] || continue
      b=$(basename $t .txt); [ "$n" != 0 ] && case "${b,,}" in title*) continue;; esac
      mv $t $out/$mod/${b}--c$n.txt; got=1
    done
    rm -rf $tmp
    [ $got = 0 ] && { rm -f $out/$mod/log-c$n.txt; break; }
  done
done
