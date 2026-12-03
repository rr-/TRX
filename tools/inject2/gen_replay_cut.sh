#!/bin/sh
# usage: gen_replay_cut.sh <mod> <cutscene> > file
# Replay that loads the title, then plays the cutscene with the given number.
# Cutscene 0 plays none and loads the title only.
cat <<R
seed_control 12345
seed_draw 12345
startup mod "$1"
config audio.master_volume 0%
config gameplay.enable_fmv 0
config gameplay.enable_legal 0
config gameplay.enable_cutscenes 1
config gameplay.enable_cinematics 0
config debug.enable_invulnerability 1
config rendering.enable_vsync 0
config window.is_maximized 0
config window.is_fullscreen 0
config window.width 640
config window.height 480

@+60:  noop
R
if [ "$2" != 0 ]; then
    echo "@+10:  cmd { cut $2 }"
    echo "@+200: noop"
fi
cat <<R
@+5:   quit
R
