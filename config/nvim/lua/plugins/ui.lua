return {
  {
    "folke/which-key.nvim",
    event = "VeryLazy",
    opts = { delay = 300, preset = "classic", spec = {
      { "<leader>a", group = "ai" }, { "<leader>g", group = "git" }, { "<leader>u", group = "toggle" },
      { "<leader>c", group = "code" }, { "<leader>r", group = "rename" },
    } },
    keys = { { "<leader>?", function() require("which-key").show({ global = true }) end, desc = "All keymaps" } },
  },
  {
    "echasnovski/mini.nvim",
    version = false,
    event = "VeryLazy",
    config = function()
      require("mini.icons").setup(); MiniIcons.mock_nvim_web_devicons()
      require("mini.pairs").setup()
      require("mini.surround").setup()
      require("mini.statusline").setup({ use_icons = true })
    end,
  },
  {
    "MeanderingProgrammer/render-markdown.nvim",
    ft = "markdown",
    dependencies = { "nvim-treesitter/nvim-treesitter", "echasnovski/mini.nvim" },
    opts = {},
  },
}
