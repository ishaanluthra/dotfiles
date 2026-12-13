/* See LICENSE file for copyright and license details. */
/* Default settings; can be overriden by command line. */

static int topbar = 1;                      /* -b  option; if 0, dmenu appears at bottom     */
static int centered = 0;                    /* -c option; centers dmenu on screen */
static int min_width = 600;                 /* minimum width when centered */
static const float menu_height_ratio = 4.0f;
/* -fn option overrides fonts[0]; default X11 font or font set */
static const char *fonts[] = {
	"Hack:size=12", "JetBrainsMono Nerd Font:size=12"
};
static const char *prompt      = NULL;      /* -p  option; prompt to the left of input field */
static const char *colors[SchemeLast][2] = {
	/*     fg         bg       */
	[SchemeNorm] = { "#8a8d8d", "#111212" },
	[SchemeSel] = { "#d4d6d6", "#1b1c1c" },
	[SchemeOut] = { "#d4d6d6", "#2a2c2c" },
	[SchemePrompt] = { "#9fe3ff", "#111212" },
};
/* -l option; if nonzero, dmenu uses vertical list with given number of lines */
static unsigned int lines      = 0;

/*
 * Characters not considered part of a word while deleting words
 * for example: " /?\"&[]"
 */
static const char worddelimiters[] = " ";

/* Size of the window border */
static unsigned int border_width = 0;

/* row height in px (line-height patch); matches dwm bar (26px) */
static unsigned int lineheight = 26;

/* text left/right padding in px (lrpad = 2 * textpad) */
static const unsigned int textpad = 14;
