local au = vim.api.nvim_create_autocmd
local grp = vim.api.nvim_create_augroup("user", { clear = true })
au("TextYankPost", { group = grp, callback = function() vim.hl.on_yank({ timeout = 120 }) end })
au("BufReadPost", {
  group = grp,
  callback = function(a)
    local m = vim.api.nvim_buf_get_mark(a.buf, '"')
    if m[1] > 0 and m[1] <= vim.api.nvim_buf_line_count(a.buf) then pcall(vim.api.nvim_win_set_cursor, 0, m) end
  end,
})
au("TermOpen", { group = grp, callback = function() vim.wo.number = false; vim.wo.relativenumber = false; vim.wo.signcolumn = "no" end })
au("VimResized", { group = grp, command = "wincmd =" })
