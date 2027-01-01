local raw = trxc.mods
local h = require("trx.internal.helpers")

---@class (partial) trx
---@field mods trx.mods

---The mods the game found for the loaded game.
---@trx.module 46
---@class (exact) trx.mods
---@trx.readonly list
---@field list trx.mods.Mod[] The mods, whether or not they are switched on.
local M = h.module("mods")

---Why a mod that another mod requires is missing.
---@enum trx.mods.Reason
local Reason = {
  ---The mod is not installed.
  NOT_INSTALLED = h.IntegerConstant,
  ---The player switched the mod off.
  SWITCHED_OFF = h.IntegerConstant,
  ---The mod lacks a requirement of its own.
  LACKS_REQUIREMENT = h.IntegerConstant,
  ---The mod is in a cycle of requirements.
  CYCLE = h.IntegerConstant,
  ---The mod is hidden, but calls `setting()` in `mod.txt`. <!--noref: mod.txt, setting()-->
  HIDDEN_WITH_SETTING = h.IntegerConstant,
  ---The mod failed to mount.
  MOUNT_FAILED = h.IntegerConstant,
}
M.Reason = h.enum("mods.Reason", "GAME_MOD_REASON", Reason)

---A mod of the loaded game. Everything on it is read-only.
---
---A script in the mod's `lua/startup/` folder receives its mod as the one
---argument of the script, so `local mod = ...` gives it this object.
---
---The player switches each mod in the gameplay settings, and the switch
---applies at the next start. A mod reads its own options with
---`trx.config.get` and watches them with `trx.signal.config`, like every
---other setting.
---
---```lua
---local bfg = trx.mods.get("bfg")
---if bfg.enabled then
---  trx.log.info(bfg.name .. " is on")
---end
---```
---@class (exact) trx.mods.Mod
---@trx.readonly id, name, description, enabled, has_switch, tab, after,
---  hidden, missing, missing_reason
---@trx.readonly exports
---@field id string The mod's identifier: its folder or archive name in lowercase.
---@field name string The mod's name in the player's language, as the settings show it. A mod with no name gives its identifier.
---@field description string? The mod's description in the player's language, or `nil` if it has none.
---@field enabled boolean Whether the mod applies in this session. The saved switch is the setting `mods.<id>.enabled`.
---@field has_switch boolean Whether the mod has a switch in the settings. A mod with `setting(switch=no)` in `mod.txt` has none and always applies. <!--noref: mod.txt-->
---@field tab string The settings tab that holds the switch of the mod: `gameplay_mods` unless `mod.txt` names another in `setting(tab=...)`. <!--noref: mod.txt, gameplay_mods-->
---@field after string? The setting that the switch sits below, from `setting(after=...)` in `mod.txt`, or `nil` if it has none. <!--noref: mod.txt-->
---@field hidden boolean Whether the mod stays out of lists that the player sees. A mod with `hidden()` in `mod.txt` has no switch and always applies. A mod with only `setting(switch=no)` has no switch too, and is not hidden. <!--noref: mod.txt, hidden()-->
---@field missing string? The id of the first mod that this mod names in `requires(...)` in `mod.txt` and that is not installed, not switched on, failed to load, or lacks a requirement of its own, or `nil` if it has them all. Where that mod is hidden and lacks a requirement of its own, this gives what it lacks instead, so that the id names a mod the player can see. The log and the description of the mod's switch name the same mod. A mod missing one does not apply. A mod in a cycle of requirements, such as one that names itself, does not apply either and gives `nil`; the mods that need it name it. <!--noref: mod.txt-->
---@field missing_reason trx.mods.Reason? Why the mod that `trx.mods.Mod.missing` names is missing, or `nil` where it names none.
---@field exports table A table that the mod's scripts fill with what other mods may use. A mod that names this mod in `requires(...)` runs its scripts later, so it finds the table filled. The table stays for the whole session. <!--noref: requires(...)-->
local Mod = h.class("mods.Mod", {
  fields = {
    id = {
      get = function(self)
        return self._id
      end,
    },
    name = {
      get = function(self)
        return raw.name(self._index)
      end,
    },
    description = {
      get = function(self)
        return raw.description(self._index)
      end,
    },
    enabled = {
      get = function(self)
        return self._enabled
      end,
    },
    has_switch = {
      get = function(self)
        return self._has_switch
      end,
    },
    tab = {
      get = function(self)
        return self._tab
      end,
    },
    after = {
      get = function(self)
        return self._after
      end,
    },
    hidden = {
      get = function(self)
        return self._hidden
      end,
    },
    missing = {
      get = function(self)
        return self._missing
      end,
    },
    missing_reason = {
      get = function(self)
        return self._missing_reason
      end,
    },
    exports = {
      get = function(self)
        return self._exports
      end,
    },
  },
})

local function wrap(index, info)
  return setmetatable({
    _index = index,
    _id = info.id,
    _enabled = info.enabled,
    _has_switch = info.has_switch,
    _tab = info.tab,
    _after = info.after,
    _hidden = info.hidden,
    _missing = info.missing,
    _missing_reason = info.missing_reason,
    _exports = {},
  }, Mod) --[[@as trx.mods.Mod]]
end

local mods = nil --[[@as trx.mods.Mod[]?]]

-- The mods are mounted before any script runs and stay for the whole session.
local function load_all()
  if mods == nil then
    mods = {}
    for i = 0, raw.count() - 1 do
      mods[#mods + 1] = wrap(i, raw.get(i))
    end
  end
  return mods
end

h.properties(M, "mods", {
  list = {
    get = function()
      return { table.unpack(load_all()) }
    end,
  },
})

---Returns the mod with an identifier.
---
---```lua
---local bfg = trx.mods.get("bfg")
---```
---@param id string The mod's identifier.
---@return trx.mods.Mod # The mod. An unknown identifier is an error.
function M.get(id)
  for _, mod in ipairs(load_all()) do
    if mod.id == id then
      return mod
    end
  end
  error(("no mod %s"):format(tostring(id)), 2)
end
