# HUD rice — design

## Intent
A desktop that feels fast and "tech genius" (user's words: Tony Stark), built for working,
learning and chasing rabbit holes, where every thread of work is visible and one key away.

## Goals
- Look of demo theme D (`rice-demo/index.html`, key 4): telemetry bar, `[bracketed]` active tag,
  uppercase spaced labels, live CPU sparkline, one ice-blue accent `#9fe3ff` for "alive" things.
- See all work at once: every workspace shows its name and window count in the bar;
  one key opens a list of all windows across workspaces.
- Rabbit holes leave notes: AI answers land in a per-thread notes file.
- Instant: no blur, no animations, no extra daemons beyond one status bar process.

## Non-goals / anti-goals
- No eww/Electron/Python widgets. No picom blur. Nothing that adds input lag.
- Never lose a current feature (gaps, cfacts, movestack, borderrule, AI keys, media keys).

## Approaches
1. **dwm-flexipatch (picked, my call).** Patches are on/off switches; keeps vanitygaps, cfacts,
   movestack. Old build kept as `~/.src/dwm-old` for rollback.
2. Hand-apply status2d, barpadding, statuscmd, rename-tag onto current dwm. Smaller code,
   but 4+ patches with manual conflict fixing; fragile.
3. Polybar/eww on top of dwm. Rejected: heavier, slower, against the speed goal.

## Build
- **dwm-flexipatch** toggles: BAR_STATUS2D, BAR_STATUSCMD, BAR_PADDING, BAR_HIDEVACANTTAGS (off by
  default, decide after trying), VANITYGAPS, CFACTS, MOVESTACK, AUTOSTART, NAMETAG (rename current
  workspace with Super+n → dmenu), BAR_TAGLABELS-style window count, CENTEREDWINDOWNAME.
  Same keybinds and rules as today; borderrule ported if flexipatch lacks it.
- **Bar:** Hack 14, JetBrains Nerd fallback for icons. Palette: current greys + `#9fe3ff` accent.
  Active tag `[NAME]` in accent; occupied grey; empty dark.
- **Status:** dwmblocks-async replaces slstatus (clickable): `✦ AI` (click → AI menu),
  CPU % + sparkline (status2d drawn bars), RAM, volume (click mute, scroll change), wifi
  (click → `nmtui` in floating kitty), clock (click → calendar notification).
- **Overview:** `Super+Tab` → dmenu list of every window as `TAG · class · title`, enter jumps there.
- **Threads:** `ai-ask` saves Q+A to `~/notes/trails/<current tag name>.md`; `Super+n` (in dmenu) adds
  a quick note to the same file. `Super+o` opens that thread's notes in floating kitty + nvim.
- **dmenu:** center + border patches, `-l 12`, HUD colors. **dunst/kitty:** match palette.

## Design review (frontend-design critique, applied)
- Risk: HUD clichés (all-caps everywhere, dot separators, neon on black). Fix: boldness goes in ONE
  place, the workspace strip: `[RUST]²  dwm¹  notes³` — current name in accent + brackets, window
  count as superscript. Everything else is quiet grey, lowercase, icon + number, no separators
  beyond spacing. Accent `#9fe3ff` = the glint on the cloud tops, used only for current tag,
  focused border, AI block.
- Inset bar (8px from edges, height 32) + hidden empty workspaces: the common r/unixporn dwm
  pattern, and it keeps the bar readable at Hack 14.
- User decision: one theme only, no switcher. Old dwm kept only as an emergency rollback.

## Left to the builder
Exact sparkline drawing method, block intervals, and which flexipatch name maps each toggle.

## Rollback
`~/.src/dwm-old` stays built; `cd ~/.src/dwm-old && sudo make install` restores today's dwm.
