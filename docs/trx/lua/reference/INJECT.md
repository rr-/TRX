---
title: Injection
order: 43
---

<!--
  GENERATED FILE - do not edit.
  Regenerate with: tools/lint/gen/lua_docs
  The public API is declared next to its implementation, in
  data/trx/ship/lua/trx/inject.lua. Edit it there.
-->

## <a id="inject" name="inject"></a>Injection module

The content a mod brings with it: meshes, animations, sounds and other data.

A game flow names the injections its levels load. A script can name
additional injections, so a mod can ship its content without changing a game
flow.

### Functions

- <a id="inject.declare" name="inject.declare"></a>[lua]`trx.inject.declare(declaration)`  
  Adds injections to every level, in addition to those named by its game flow.

  The function runs before each level loads its content. It can read the
  current settings and return a different list for each level.

  In a mod, a name is a path from the root of the mod, such as
  "mymod_models.bin". In a loose script, the game looks for a name in this
  order: beside the script, for a name without a folder; below the game
  folder, such as "injections/wall_crystals.bin"; and in the injections
  folder. Use [`trx.files.exists`](FILES.md#files.exists) to check whether a file exists.

  An entry can also insert a moveable of a .wad2 file, as Tomb Editor's
  WadTool saves it. `insert` names the file, `slot` the moveable's slot in the
  file, and `as` the catalog name the object takes in the level. The name is
  minted when the catalog does not hold it. Entries that name the same file
  read it once. The file is found as a plain name is.

  Parameters:
  - <a id="inject.declare.declaration" name="inject.declare.declaration"></a>**`declaration`** (function). Called before each level loads and returns a list of file names and inserts.

  Example:
  ```lua
  trx.inject.declare(function()
    local files = { "mymod_models.bin" }
    if trx.config.get("visuals.enable_ps1_crystals") then
      files[#files + 1] = "injections/wall_crystals.bin"
    end
    return files
  end)
  ```

  Example:
  ```lua
  trx.inject.declare(function()
    return {
      { insert = "content.wad2", slot = 0, as = "mymod:statue" },
      { insert = "content.wad2", slot = 1, as = "mymod:statue_broken" },
    }
  end)
  ```
