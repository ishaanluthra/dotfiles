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
| Alt+Shift+Return | terminal |
| Alt+p | dmenu |
| Alt+a | ask Claude |
| Alt+Shift+a | act on selection |
| Alt+c | shell command |
| Alt+s | explain screenshot |
| Alt+` | chat |
| Alt+n | name workspace |
| Alt+Tab | window overview |
| Alt+o | workspace notes |
| Alt+Escape | previous workspace |
| Alt+Ctrl+Shift+q | restart dwm |
| Alt+Shift+q | quit |
| Alt+Alt+… | gaps |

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
| Alt+p | hud launcher: windows, apps, commands; `=` calc, `>` AI shell command, `/` files, `!` shell, anything else asks Claude |
| Alt+Shift+p | plain dmenu_run |
| Alt+` | scratchpad terminal |
| Alt+u | scratchpad notes |
| Alt+m | scratchpad music (spotify_player) |
| Alt+Shift+` | Claude chat |
| Alt+[ / ] | previous / next occupied workspace |
| Print / Shift+Print / Ctrl+Print | area to clipboard / full to ~/pics/screens / full to clipboard |

Extra packages: clipmenu unclutter playerctl spotify-player flameshot xcb-util (xcb-res for swallow).

## Round one (v5)

| Key / prefix | Action |
|---|---|
| Alt+g / `@ name` in hud | project switcher: tmux session per project (nvim | claude, plus a shell window) |
| `?query` in hud | web search; bangs `?aw` Arch wiki, `?gh`, `?yt`, `?so`, `?mdn`, `?r` reddit; default DuckDuckGo |
| Alt+/ | search every line of ~/notes, open at the match |
| Alt+Shift+y / `, text` in hud | capture selection (or text) into ~/notes/daily/DATE.md with the source window |
| bar `Ω ai ●` | a Claude Code session finished (>20s) or needs you; hooks: `claude-ping` on UserPromptSubmit/Stop/Notification |

AI hotkeys default to Haiku to save usage (`AI_MODEL=sonnet` to override). Unmatched hud text asks before calling Claude.

| Alt+Shift+/ (Alt+?) | searchable cheatsheet of every shortcut, read live from dwm config.h |

Neovim: lean IDE in config/nvim (lazy.nvim, native LSP, blink.cmp, treesitter, fzf-lua, oil, gitsigns, conform, which-key). `space ?` lists all nvim keys.

## Ω — learning co-pilot (v6)

| Key | Action |
|---|---|
| Super+Space | talk to Ω (press again to stop; auto-stops on silence). Local commands (pause, back 30, faster, open my X notes, new workspace for X, cinema, save that) cost no AI; questions go to Claude Haiku with the video transcript + topic as context, answered aloud + as a card + saved to the topic trail |
| Super+Shift+Space | stop Ω speaking |
| Super+q | Ω quiz on the current video/topic; misses go to ~/notes/review with a due date |
| Alt+v | play copied link in mpv (subtitles fetched so Ω can read along); `[ ]` speed |
| Alt+Shift+f | cinema mode (bar hidden + fullscreen) |
| overlay | `omega-overlay`: click-through ice-blue edge glow + "Ω working" card while any Claude session runs (driven by claude-ping hooks). Build: `cd omega-overlay && make && make install` |

Voice needs: `sudo pacman -S whisper-cpp` + ggml-base.en model in ~/.cache/omega/models, and optionally piper (AUR piper-tts-bin) + a voice in ~/.cache/omega/voices. Without them Ω falls back to typed input and espeak-ng. Daily AI call cap in ~/.config/omega/config.
