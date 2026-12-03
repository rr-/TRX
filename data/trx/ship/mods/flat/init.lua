-- Adds the flat menu of the original TR4 to the menus that the setting
-- ui.menu_system picks from. It draws no frames, as the original draws none,
-- and leaves to the ring what it does not draw.

local pause = require(".pause")
local screen = require(".screen")

require("common.ui.menu").provide("flat", {
  open = screen.open,
  open_pause = pause.open,
  open_save_load = screen.open_save_load,
  frames_shown = false,
  compass_stats = false,
  instant_save_load = true,
})
