-- Draws the game's menu with the menu that the setting ui.menu_system picks.
-- The menus come from mods: the ring mod adds the inventory ring and the
-- setting, and the flat mod adds the flat menu of the original TR4. A menu
-- leaves to the other menus what it does not draw. The pause screen and the
-- quick save and load screens follow the pick where the menu draws them; the
-- pause screen and the passport draw them otherwise.
-- When the picked menu is not installed, another menu draws in its place.
-- A change of the pick waits until no menu is open, so that a menu keeps the
-- system it opened with, as a change of the inventory background does.
--
-- Usage:
--   require("common.ui.menu").setup()
--   require("common.ui.menu").provide("ring", { open = screen.open })

local passport = require("common.ui.screens.passport")
local pause = require("common.ui.screens.pause")

local M = {}

local SETTING = "ui.menu_system"

---@class common.ui.menu.Menu
---@field id string The value of the setting that picks the menu.
---@field open fun(ctx: trx.ui.MenuContext): trx.ui.StackLayer? Opens the menu, or returns nil to leave it to another menu.
---@field open_pause? fun(ctx: trx.ui.PauseContext): trx.ui.StackLayer Opens the pause screen.
---@field open_save_load? fun(ctx: trx.ui.SaveLoadContext): trx.ui.StackLayer Opens the quick save and load screens.
---@field frames_shown? boolean Whether the screens draw their frames. Defaults to true.
---@field compass_stats? boolean Whether the menu draws the statistics with the compass. Defaults to true.
---@field instant_save_load? boolean Whether the menu always opens the save slots directly. Defaults to false.

-- The menus in the order they were provided.
---@type common.ui.menu.Menu[]
local menus = {}

-- The menu as last applied, and how many menus are open.
---@type common.ui.menu.Menu?
local current = nil
local open_count = 0

-- The value of the setting that was last reported as missing.
local reported = nil

local function picked()
  local ok, value = pcall(trx.config.get, SETTING)
  if ok then
    return value
  end
  return nil
end

local function find(id)
  for _, menu in ipairs(menus) do
    if menu.id == id then
      return menu
    end
  end
  return nil
end

-- Applies the picked menu, unless a menu is open.
local function follow()
  if open_count > 0 then
    return
  end
  current = find(picked()) or menus[1]
  trx.ui.frames_shown = current == nil or current.frames_shown ~= false
end

-- Applies the picked menu as a menu opens.
local function begin()
  follow()
  local id = picked()
  if current ~= nil and id ~= nil and current.id ~= id and reported ~= id then
    reported = id
    trx.log.warn(
      ("the menu %s is not installed; the menu %s opens instead"):format(
        id,
        current.id
      )
    )
  end
end

-- Keeps the picked menu while the layer is open, and applies the pick again
-- once it closes.
local function hold(ctx, layer)
  if layer ~= nil then
    open_count = open_count + 1
    ctx:on_end(function()
      open_count = open_count - 1
      follow()
    end)
  end
  return layer
end

-- Returns whether no menu opens, so that Lara refuses the lock. In TR4, a
-- menu opens at a lock only when Lara carries the item that fits it, as in
-- the original.
---@param ctx trx.ui.MenuContext
---@return boolean
local function refuses(ctx)
  return trx.game.version == 4
    and ctx.mode == trx.ui.MenuMode.KEYS
    and ctx.key ~= nil
    and not trx.inventory.has(ctx.key)
end

local function open(ctx)
  if refuses(ctx) then
    return nil
  end
  begin()
  if current == nil then
    trx.log.error("no menu is installed: the game has no inventory")
    return nil
  end
  local layer = current.open(ctx)
  for _, menu in ipairs(menus) do
    if layer ~= nil then
      break
    end
    if menu ~= current then
      layer = menu.open(ctx)
    end
  end
  return hold(ctx, layer)
end

local function open_pause(ctx)
  begin()
  if current ~= nil and current.open_pause ~= nil then
    return hold(ctx, current.open_pause(ctx))
  end
  return hold(ctx, pause.open(ctx))
end

local function open_save_load(ctx)
  begin()
  if current ~= nil and current.open_save_load ~= nil then
    return hold(ctx, current.open_save_load(ctx))
  end
  return hold(ctx, passport.open_save_load(ctx))
end

-- Adds a menu that the setting can pick. Called once for each menu, from the
-- script of its mod.
---@param id string The value of the setting that picks the menu.
---@param menu table The fields of common.ui.menu.Menu but the id.
function M.provide(id, menu)
  if find(id) ~= nil then
    error(("menu '%s' is provided twice"):format(tostring(id)), 2)
  end
  if type(menu) ~= "table" or type(menu.open) ~= "function" then
    error(("menu '%s' has no open function"):format(tostring(id)), 2)
  end
  menu.id = id
  menus[#menus + 1] = menu
  follow()
end

-- Returns the menu that the menus open with, or nil when no menu is
-- installed.
---@return common.ui.menu.Menu?
function M.current()
  return find(picked()) or menus[1]
end

-- Draws the menus. Called once, from a global script.
function M.setup()
  follow()
  if picked() ~= nil then
    trx.signal.config(SETTING):on(follow)
  end
  trx.ui.screens.define(trx.ui.Screen.MENU, open)
  trx.ui.screens.define(trx.ui.Screen.SAVE_LOAD, open_save_load)
  trx.ui.screens.define(trx.ui.Screen.PAUSE, open_pause)
end

return M
