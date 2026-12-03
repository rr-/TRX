---
title: Injection
order: 43
---

<!--
  GENERATED FILE - do not edit.
  Regenerate with: tools/lint/gen/lua_docs
  The public API is declared next to its implementation, in
  src/lua/trx/inject.lua. Edit it there.
-->

## <a id="inject" name="inject"></a>Injection module

The content a mod brings with it: meshes, animations, sounds and other data.

A mod is a folder, or a `.zip` file of one, with a `mod.txt`. The injections
guide describes the folders TRX finds mods in, and what a `mod.txt` holds.

### Enums

- <a id="inject.State" name="inject.State"></a>[lua]`trx.inject.State`

    Whether a mod loads, and why not.

    - `trx.inject.State.LOADED`  
        The mod loads, though it may have nothing for the current level.
    - `trx.inject.State.FAILED`  
        The mod has an error, or its script stopped with an error.
    - `trx.inject.State.SKIPPED`  
        The mod has a section for the current level file, and the level changed.
    - `trx.inject.State.DISABLED`  
        The mod, or its section for the current level, is disabled.
    - `trx.inject.State.OFF`  
        A setting turns the mod off.
    - `trx.inject.State.OTHER_GAME`  
        The mod is for other games.

### Structures

- <a id="inject.Mod" name="inject.Mod"></a>[lua]`trx.inject.Mod`

    The status of an installed mod.

    Properties:
    - <a id="inject.Mod.id" name="inject.Mod.id"></a>**`id`**: string. The id of the mod.
    - <a id="inject.Mod.reason" name="inject.Mod.reason"></a>**`reason`**: string. Why the mod does not load. For a mod that loads, the
      shader calls that the game dropped, or `nil`.
    - <a id="inject.Mod.state" name="inject.Mod.state"></a>**`state`**: [trx.inject.State](#inject.State). Whether the mod loads.

### Functions

- <a id="inject.list" name="inject.list"></a>[lua]`trx.inject.list()`  
  Returns every installed mod with its status, the mods for other games
  too. The list is in the order that TRX finds the mods, which is not the
  load order. The status changes when a level loads.

  Returns: a list of [trx.inject.Mod](#inject.Mod).

  Example:
  ```lua
  for _, mod in ipairs(trx.inject.list()) do
    if mod.state == trx.inject.State.FAILED then
      trx.log.info(mod.id .. ": " .. mod.reason)
    end
  end
  ```
