# dotfiles — dwm hud

![screenshot](docs/screenshot.png)

Dark grey HUD over a cloud wallpaper, Greek workspace tags, ice-blue accent.

## Components

- dwm, built from dwm-flexipatch
- dmenu with center and border patches
- dwmblocks-async for the status bar
- kitty terminal
- picom compositor
- dunst notifications
- Claude scripts (`ai-*`) for hotkey-driven AI actions

## Requirements

Arch packages:

- Build: `libx11 libxft libxinerama freetype2 fontconfig`
- Runtime: `kitty picom dunst feh xdotool xclip` plus dmenu build deps
- Fonts: `ttf-hack ttf-jetbrains-mono-nerd`
- Claude Code CLI, for the `ai-*` scripts

## Install

    git clone https://github.com/ishaanluthra/dotfiles ~/dotfiles
    cd ~/dotfiles
    ./install.sh

`install.sh` backs up existing files to `<path>.bak-YYYY-MM-DD`, symlinks bin, config and xinitrc into place, and prints the `sudo make install` commands for dwm, dmenu and dwmblocks-async. It does not run them. It is safe to re-run. Set your wallpaper with feh (`wallpaper/clouds.webp`) and write `~/.fehbg`, which `xinitrc` calls.

## Keybinds

Super is the mod key.

| Keys | Action |
| --- | --- |
| Super+Shift+Return | terminal |
| Super+p | dmenu |
| Super+a | ask Claude |
| Super+Shift+a | act on selection |
| Super+c | shell command |
| Super+s | explain screenshot |
| Super+` | chat |
| Super+n | name workspace |
| Super+Tab | window overview |
| Super+o | workspace notes |
| Super+Escape | previous workspace |
| Super+Ctrl+Shift+q | restart dwm |
| Super+Shift+q | quit |
| Super+Alt+… | gaps |

The AI scripts call `claude -p` with the model in `AI_MODEL` (default `sonnet`).

## Credits

- [bakkeby/dwm-flexipatch](https://github.com/bakkeby/dwm-flexipatch)
- [UtkarshVerma/dwmblocks-async](https://github.com/UtkarshVerma/dwmblocks-async)
- [suckless.org](https://suckless.org) (dwm, dmenu)
- Wallpaper: source unknown — replace if you know the author.

Upstream licenses are kept in each source directory.

## Workflow keys (v4)

| Key | Action |
|---|---|
| Super+p | hud launcher: windows, apps, commands; `=` calc, `>` AI shell command, `/` files, `!` shell, anything else asks Claude |
| Super+Shift+p | plain dmenu_run |
| Super+` | scratchpad terminal |
| Super+u | scratchpad notes |
| Super+m | scratchpad music (spotify_player) |
| Super+Shift+` | Claude chat |
| Super+[ / ] | previous / next occupied workspace |
| Print / Shift+Print / Ctrl+Print | area to clipboard / full to ~/pics/screens / full to clipboard |

Extra packages: clipmenu unclutter playerctl spotify-player flameshot xcb-util (xcb-res for swallow).
