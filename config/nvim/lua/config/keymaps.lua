local map = vim.keymap.set
map("n", "<Esc>", "<cmd>nohlsearch<cr>")
map("n", "<leader>ee", "<cmd>Oil<cr>", { desc = "Explorer (oil)" }) -- was :Ex
map("n", "<C-h>", "<C-w>h"); map("n", "<C-j>", "<C-w>j")
map("n", "<C-k>", "<C-w>k"); map("n", "<C-l>", "<C-w>l")
map("v", "<", "<gv"); map("v", ">", ">gv")
map("n", "<leader>w", "<cmd>w<cr>", { desc = "Write" })
map("n", "<leader>q", "<cmd>q<cr>", { desc = "Quit" })
map("n", "<leader>x", "<cmd>bdelete<cr>", { desc = "Close buffer" })
map("t", "<Esc><Esc>", "<C-\\><C-n>", { desc = "Terminal normal mode" })

-- Claude in a terminal split at project root
map("n", "<leader>ac", function()
  local root = vim.fs.root(0, { ".git" }) or vim.fn.getcwd()
  vim.cmd("botright vsplit")
  vim.cmd("lcd " .. vim.fn.fnameescape(root))
  vim.cmd("terminal claude")
  vim.cmd("startinsert")
end, { desc = "Claude (terminal split)" })

-- format on save toggle
map("n", "<leader>uf", function()
  vim.g.autoformat = not vim.g.autoformat
  vim.notify("Format on save: " .. (vim.g.autoformat and "on" or "off"))
end, { desc = "Toggle format on save" })
