#!/bin/sh
export PATH="$HOME/.local/bin:$PATH"
xset r rate 200 40
"$HOME/.fehbg"
picom -b
command -v clipmenud >/dev/null && clipmenud &
command -v unclutter >/dev/null && unclutter --timeout 2 --jitter 5 --ignore-scrolling &
dwmblocks &
exec dwm
