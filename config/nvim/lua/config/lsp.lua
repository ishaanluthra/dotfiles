-- Native LSP (nvim 0.11+). nvim-lspconfig is only a data source for lsp/*.lua.
vim.diagnostic.config({
  virtual_text = { spacing = 2, prefix = "●", source = "if_many" },
  signs = { text = { [vim.diagnostic.severity.ERROR] = "E", [vim.diagnostic.severity.WARN] = "W",
    [vim.diagnostic.severity.INFO] = "I", [vim.diagnostic.severity.HINT] = "H" } },
  underline = true, update_in_insert = false, severity_sort = true,
  float = { border = "single", source = true },
})

local caps = require("blink.cmp").get_lsp_capabilities()
vim.lsp.config("*", { capabilities = caps })
vim.lsp.config("lua_ls", {
  settings = { Lua = { runtime = { version = "LuaJIT" }, diagnostics = { globals = { "vim" } },
    workspace = { checkThirdParty = false }, telemetry = { enable = false } } },
})

local servers = {
  lua_ls = "lua-language-server", basedpyright = "basedpyright-langserver", pyright = "pyright-langserver",
  ts_ls = "typescript-language-server", bashls = "bash-language-server",
  clangd = "clangd", rust_analyzer = "rust-analyzer",
}
local mason_bin = vim.fn.stdpath("data") .. "/mason/bin/"
local function has(bin) return vim.fn.executable(bin) == 1 or vim.uv.fs_stat(mason_bin .. bin) ~= nil end
local enable = {}
for name, bin in pairs(servers) do
  if has(bin) and not (name == "pyright" and has("basedpyright-langserver")) then enable[#enable + 1] = name end
end
vim.lsp.enable(enable)

vim.api.nvim_create_autocmd("LspAttach", {
  callback = function(a)
    local m = function(k, f, d) vim.keymap.set("n", k, f, { buffer = a.buf, desc = d }) end
    m("gd", vim.lsp.buf.definition, "Go to definition")
    m("gr", vim.lsp.buf.references, "References")
    m("K", vim.lsp.buf.hover, "Hover")
    m("<leader>rn", vim.lsp.buf.rename, "Rename")
    m("<leader>ca", vim.lsp.buf.code_action, "Code action")
    m("[d", function() vim.diagnostic.jump({ count = -1, float = true }) end, "Prev diagnostic")
    m("]d", function() vim.diagnostic.jump({ count = 1, float = true }) end, "Next diagnostic")
    m("<leader>f", function() require("conform").format({ async = true, lsp_format = "fallback" }) end, "Format")
  end,
})
