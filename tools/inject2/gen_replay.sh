#!/bin/sh
# usage: gen.sh <mod> <level-num> > file
cat <<R
seed_control 12345
seed_draw 12345
startup mod "$1"
startup level-num $2
config audio.master_volume 0%
config gameplay.enable_fmv 0
config gameplay.enable_legal 0
config gameplay.enable_cutscenes 0
config gameplay.enable_cinematics 0
config debug.enable_invulnerability 1
config rendering.enable_vsync 0
config window.is_maximized 0
config window.is_fullscreen 0
config window.width 640
config window.height 480

@+60:  noop
@+120: noop
@+5:   quit
R
