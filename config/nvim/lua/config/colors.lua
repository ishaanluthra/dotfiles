-- Minimal scheme from desktop palette (opaque bg).
local M = {}
local c = {
  bg = "#111212", alt = "#2a2c2c", border = "#3a3c3c", dim = "#8a8d8d", fg = "#d4d6d6", acc = "#9fe3ff",
  red = "#e08a8a", grn = "#a5d6a7", yel = "#e6d49a", blu = "#8fb4d9", mag = "#c3a6e0", cyn = "#8ad6d0",
}
function M.setup()
  vim.cmd("hi clear")
  vim.o.background = "dark"
  vim.g.colors_name = "rice"
  local h = function(n, v) vim.api.nvim_set_hl(0, n, v) end
  local groups = {
    Normal = { fg = c.fg, bg = c.bg }, NormalFloat = { fg = c.fg, bg = c.bg },
    FloatBorder = { fg = c.border, bg = c.bg }, WinSeparator = { fg = c.border },
    SignColumn = { bg = c.bg }, LineNr = { fg = c.dim }, CursorLineNr = { fg = c.acc, bold = true },
    CursorLine = { bg = "#181a1a" }, Visual = { bg = c.alt }, Search = { fg = c.bg, bg = c.acc },
    IncSearch = { fg = c.bg, bg = c.fg }, MatchParen = { fg = c.acc, bold = true },
    Pmenu = { fg = c.fg, bg = c.bg }, PmenuSel = { fg = c.fg, bg = c.alt }, PmenuSbar = { bg = c.alt }, PmenuThumb = { bg = c.border },
    StatusLine = { fg = c.fg, bg = c.alt }, StatusLineNC = { fg = c.dim, bg = c.bg },
    EndOfBuffer = { fg = c.bg }, NonText = { fg = c.border }, Whitespace = { fg = c.border },
    Folded = { fg = c.dim, bg = c.alt }, Directory = { fg = c.acc }, Title = { fg = c.acc, bold = true },
    ErrorMsg = { fg = c.red }, WarningMsg = { fg = c.yel }, Question = { fg = c.acc },
    Comment = { fg = c.dim, italic = true }, Constant = { fg = c.cyn }, String = { fg = c.grn },
    Character = { link = "String" }, Number = { fg = c.yel }, Boolean = { fg = c.yel },
    Identifier = { fg = c.fg }, Function = { fg = c.acc }, Statement = { fg = c.mag }, Operator = { fg = c.dim },
    PreProc = { fg = c.blu }, Type = { fg = c.blu }, Special = { fg = c.cyn }, Delimiter = { fg = c.dim },
    Todo = { fg = c.bg, bg = c.yel }, Error = { fg = c.red },
    DiffAdd = { bg = "#1c2a1f" }, DiffChange = { bg = "#1c2430" }, DiffDelete = { fg = c.red, bg = "#2a1c1c" }, DiffText = { bg = "#2a3a4a" },
    DiagnosticError = { fg = c.red }, DiagnosticWarn = { fg = c.yel }, DiagnosticInfo = { fg = c.blu }, DiagnosticHint = { fg = c.dim },
    DiagnosticUnderlineError = { undercurl = true, sp = c.red }, DiagnosticUnderlineWarn = { undercurl = true, sp = c.yel },
    GitSignsAdd = { fg = c.grn }, GitSignsChange = { fg = c.blu }, GitSignsDelete = { fg = c.red },
    Added = { fg = c.grn }, Changed = { fg = c.blu }, Removed = { fg = c.red },
    ["@variable"] = { fg = c.fg }, ["@property"] = { fg = c.fg }, ["@variable.builtin"] = { fg = c.mag },
    ["@keyword"] = { fg = c.mag }, ["@punctuation"] = { fg = c.dim }, ["@tag"] = { fg = c.blu },
    ["@markup.heading"] = { fg = c.acc, bold = true }, ["@markup.link"] = { fg = c.acc, underline = true },
    BlinkCmpMenuBorder = { fg = c.border }, BlinkCmpMenuSelection = { bg = c.alt },
    OilDir = { fg = c.acc }, WhichKey = { fg = c.acc }, WhichKeyDesc = { fg = c.fg },
    MiniStatuslineModeNormal = { fg = c.bg, bg = c.acc, bold = true },
    MiniStatuslineModeInsert = { fg = c.bg, bg = c.grn, bold = true },
    MiniStatuslineModeVisual = { fg = c.bg, bg = c.mag, bold = true },
    MiniStatuslineModeReplace = { fg = c.bg, bg = c.red, bold = true },
    MiniStatuslineModeCommand = { fg = c.bg, bg = c.yel, bold = true },
    MiniStatuslineModeOther = { fg = c.bg, bg = c.dim, bold = true },
    MiniStatuslineDevinfo = { fg = c.fg, bg = c.alt }, MiniStatuslineFilename = { fg = c.dim, bg = c.bg },
    MiniStatuslineFileinfo = { fg = c.fg, bg = c.alt }, MiniStatuslineInactive = { fg = c.dim, bg = c.bg },
  }
  for n, v in pairs(groups) do h(n, v) end
end
return M
