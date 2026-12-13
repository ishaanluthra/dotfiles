#!/bin/sh
export PATH="$HOME/.local/bin:$PATH"
"$HOME/.fehbg"
picom -b
dwmblocks &
exec dwm
