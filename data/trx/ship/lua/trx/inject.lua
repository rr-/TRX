local raw = trxc.inject
local h = require("trx.internal.helpers")

---@class (partial) trx
---@field inject trx.inject

---The content a mod brings with it: meshes, animations, sounds and other data.
---
---A game flow names the injections its levels load. A script can name
---additional injections, so a mod can ship its content without changing a game
---flow.
---@trx.module 43 Injection
---@class (exact) trx.inject
local M = h.module("inject")

---Adds injections to every level, in addition to those named by its game flow.
---
---The function runs before each level loads its content. It can read the
---current settings and return a different list for each level.
---
---In a mod, a name is a path from the root of the mod, such as
---"mymod_models.bin". In a loose script, the game looks for a name in this
---order: beside the script, for a name without a folder; below the game
---folder, such as "injections/wall_crystals.bin"; and in the injections
---folder. Use `trx.files.exists` to check whether a file exists.
---
---```lua
---trx.inject.declare(function()
---  local files = { "mymod_models.bin" }
---  if trx.config.get("visuals.enable_ps1_crystals") then
---    files[#files + 1] = "injections/wall_crystals.bin"
---  end
---  return files
---end)
---```
---
---An entry can also insert a moveable of a .wad2 file, as Tomb Editor's
---WadTool saves it. `insert` names the file, `slot` the moveable's slot in the
---file, and `as` the catalog name the object takes in the level. The name is
---minted when the catalog does not hold it. Entries that name the same file
---read it once. The file is found as a plain name is.
---<!--noref: insert--><!--noref: slot--><!--noref: as-->
---
---```lua
---trx.inject.declare(function()
---  return {
---    { insert = "content.wad2", slot = 0, as = "mymod:statue" },
---    { insert = "content.wad2", slot = 1, as = "mymod:statue_broken" },
---  }
---end)
---```
---@param declaration function Called before each level loads and returns a list of file names and inserts.
---@type fun(declaration: function)
M.declare = raw.declare
