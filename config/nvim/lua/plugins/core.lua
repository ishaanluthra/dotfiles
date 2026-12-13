return {
  { "mason-org/mason.nvim", cmd = { "Mason", "MasonInstall", "MasonUpdate" }, opts = {} },
  { "neovim/nvim-lspconfig", lazy = false }, -- provides lsp/*.lua defaults only
  {
    "saghen/blink.cmp",
    version = "1.*",
    event = "InsertEnter",
    dependencies = { "rafamadriz/friendly-snippets" },
    opts = {
      keymap = { preset = "default" },
      completion = { documentation = { auto_show = true, auto_show_delay_ms = 300 } },
      sources = { default = { "lsp", "path", "snippets", "buffer" } },
      fuzzy = { implementation = "prefer_rust_with_warning" },
    },
    opts_extend = { "sources.default" },
  },
  {
    "nvim-treesitter/nvim-treesitter",
    branch = "main",
    lazy = false,
    build = ":TSUpdate",
    config = function()
      local langs = { "lua", "vim", "vimdoc", "bash", "c", "cpp", "python", "javascript", "typescript",
        "tsx", "json", "rust", "markdown", "markdown_inline" }
      local ts = require("nvim-treesitter")
      ts.setup({})
      local have = ts.get_installed and ts.get_installed() or {}
      local missing = vim.tbl_filter(function(l) return not vim.list_contains(have, l) end, langs)
      if #missing > 0 then ts.install(missing) end
      vim.api.nvim_create_autocmd("FileType", {
        callback = function(a)
          local lang = vim.treesitter.language.get_lang(a.match) or a.match
          if pcall(vim.treesitter.start, a.buf, lang) then
            vim.bo[a.buf].indentexpr = "v:lua.require'nvim-treesitter'.indentexpr()"
          end
        end,
      })
    end,
  },
  {
    "stevearc/conform.nvim",
    event = "BufWritePre",
    cmd = "ConformInfo",
    opts = {
      formatters_by_ft = {
        lua = { "stylua" }, python = { "ruff_format" }, sh = { "shfmt" }, bash = { "shfmt" },
        c = { "clang-format" }, cpp = { "clang-format" },
        javascript = { "prettierd", "prettier", stop_after_first = true },
        typescript = { "prettierd", "prettier", stop_after_first = true },
        typescriptreact = { "prettierd", "prettier", stop_after_first = true },
        json = { "prettierd", "prettier", stop_after_first = true },
        markdown = { "prettierd", "prettier", stop_after_first = true },
        rust = { "rustfmt" },
      },
      format_on_save = function()
        if vim.g.autoformat == false then return end
        return { timeout_ms = 1000, lsp_format = "fallback" }
      end,
    },
  },
}
