#!/bin/sh
export PATH="$HOME/.local/bin:$PATH"
xset r rate 200 40
[ -x "$HOME/.fehbg" ] && "$HOME/.fehbg"
picom -b
command -v clipmenud >/dev/null && clipmenud &
command -v unclutter >/dev/null && unclutter --timeout 2 --jitter 5 --ignore-scrolling &
command -v dwmblocks >/dev/null && dwmblocks &
command -v dunst >/dev/null && dunst &
exec dwm
