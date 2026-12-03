local raw = trxc.inject
local h = require("trx.internal.helpers")

---@class (partial) trx
---@field inject trx.inject

---The content a mod brings with it: meshes, animations, sounds and other data.
---
---A mod is a folder, or a `.zip` file of one, with a `mod.txt`. The injections
---guide describes the folders TRX finds mods in, and what a `mod.txt` holds.
---<!--noref: mod.txt-->
---@trx.module 43 Injection
---@class (exact) trx.inject
local M = h.module("inject")

---Whether a mod loads, and why not.
---@enum trx.inject.State
local State = {
  ---The mod loads, though it may have nothing for the current level.
  LOADED = h.IntegerConstant,
  ---The mod has an error, or its script stopped with an error.
  FAILED = h.IntegerConstant,
  ---The mod has a section for the current level file, and the level changed.
  SKIPPED = h.IntegerConstant,
  ---The mod, or its section for the current level, is disabled.
  DISABLED = h.IntegerConstant,
  ---A setting turns the mod off.
  OFF = h.IntegerConstant,
  ---The mod is for other games.
  OTHER_GAME = h.IntegerConstant,
}
M.State = h.enum("inject.State", "INJECT2_MOD_STATE", State)

---The status of an installed mod.
---@trx.record
---@class trx.inject.Mod
---@field id string The id of the mod.
---@field state trx.inject.State Whether the mod loads.
---@field reason string? Why the mod does not load. For a mod that loads, the
---  shader calls that the game dropped, or `nil`.

---Returns every installed mod with its status, the mods for other games
---too. The list is in the order that TRX finds the mods, which is not the
---load order. The status changes when a level loads.
---
---```lua
---for _, mod in ipairs(trx.inject.list()) do
---  if mod.state == trx.inject.State.FAILED then
---    trx.log.info(mod.id .. ": " .. mod.reason)
---  end
---end
---```
---@return trx.inject.Mod[]
---@type fun(): trx.inject.Mod[]
M.list = raw.list
