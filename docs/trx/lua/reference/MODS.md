---
title: Mods
order: 46
---

<!--
  GENERATED FILE - do not edit.
  Regenerate with: tools/lint/gen/lua_docs
  The public API is declared next to its implementation, in
  data/trx/ship/lua/trx/mods.lua. Edit it there.
-->

## <a id="mods" name="mods"></a>Mods module

The mods the game found for the loaded game.

### Properties

- <a id="mods.list" name="mods.list"></a>**`trx.mods.list`** (a list of [trx.mods.Mod](#mods.Mod)). The mods, whether or not they are switched on. *(read-only)*

### Enums

- <a id="mods.Reason" name="mods.Reason"></a>[lua]`trx.mods.Reason`

    Why a mod that another mod requires is missing.

    - `trx.mods.Reason.NOT_INSTALLED`  
        The mod is not installed.
    - `trx.mods.Reason.SWITCHED_OFF`  
        The player switched the mod off.
    - `trx.mods.Reason.LACKS_REQUIREMENT`  
        The mod lacks a requirement of its own.
    - `trx.mods.Reason.CYCLE`  
        The mod is in a cycle of requirements.
    - `trx.mods.Reason.HIDDEN_WITH_SETTING`  
        The mod is hidden, but calls `setting()` in `mod.txt`.
    - `trx.mods.Reason.MOUNT_FAILED`  
        The mod failed to mount.

### Structures

- <a id="mods.Mod" name="mods.Mod"></a>[lua]`trx.mods.Mod`

    A mod of the loaded game. Everything on it is read-only.

    A script in the mod's `lua/startup/` folder receives its mod as the one
    argument of the script, so `local mod = ...` gives it this object.

    The player switches each mod in the gameplay settings, and the switch
    applies at the next start. A mod reads its own options with
    [`trx.config.get`](CONFIG.md#config.get) and watches them with [`trx.signal.config`](SIGNAL.md#signal.config), like every
    other setting.

    Properties:
    - <a id="mods.Mod.after" name="mods.Mod.after"></a>**`after`**: string. The setting that the switch sits below, from `setting(after=...)` in `mod.txt`, or `nil` if it has none. *(read-only)*
    - <a id="mods.Mod.description" name="mods.Mod.description"></a>**`description`**: string. The mod's description in the player's language, or `nil` if it has none. *(read-only)*
    - <a id="mods.Mod.enabled" name="mods.Mod.enabled"></a>**`enabled`**: boolean. Whether the mod applies in this session. The saved switch is the setting `mods.<id>.enabled`. *(read-only)*
    - <a id="mods.Mod.exports" name="mods.Mod.exports"></a>**`exports`**: table. A table that the mod's scripts fill with what other mods may use. A mod that names this mod in `requires(...)` runs its scripts later, so it finds the table filled. The table stays for the whole session. *(read-only)*
    - <a id="mods.Mod.has_switch" name="mods.Mod.has_switch"></a>**`has_switch`**: boolean. Whether the mod has a switch in the settings. A mod with `setting(switch=no)` in `mod.txt` has none and always applies. *(read-only)*
    - <a id="mods.Mod.hidden" name="mods.Mod.hidden"></a>**`hidden`**: boolean. Whether the mod stays out of lists that the player sees. A mod with `hidden()` in `mod.txt` has no switch and always applies. A mod with only `setting(switch=no)` has no switch too, and is not hidden. *(read-only)*
    - <a id="mods.Mod.id" name="mods.Mod.id"></a>**`id`**: string. The mod's identifier: its folder or archive name in lowercase. *(read-only)*
    - <a id="mods.Mod.missing" name="mods.Mod.missing"></a>**`missing`**: string. The id of the first mod that this mod names in `requires(...)` in `mod.txt` and that is not installed, not switched on, failed to load, or lacks a requirement of its own, or `nil` if it has them all. Where that mod is hidden and lacks a requirement of its own, this gives what it lacks instead, so that the id names a mod the player can see. The log and the description of the mod's switch name the same mod. A mod missing one does not apply. A mod in a cycle of requirements, such as one that names itself, does not apply either and gives `nil`; the mods that need it name it. *(read-only)*
    - <a id="mods.Mod.missing_reason" name="mods.Mod.missing_reason"></a>**`missing_reason`**: [trx.mods.Reason](#mods.Reason). Why the mod that [`missing`](#mods.Mod.missing) names is missing, or `nil` where it names none. *(read-only)*
    - <a id="mods.Mod.name" name="mods.Mod.name"></a>**`name`**: string. The mod's name in the player's language, as the settings show it. A mod with no name gives its identifier. *(read-only)*
    - <a id="mods.Mod.tab" name="mods.Mod.tab"></a>**`tab`**: string. The settings tab that holds the switch of the mod: `gameplay_mods` unless `mod.txt` names another in `setting(tab=...)`. *(read-only)*

### Functions

- <a id="mods.get" name="mods.get"></a>[lua]`trx.mods.get(id)`  
  Returns the mod with an identifier.

  Parameters:
  - <a id="mods.get.id" name="mods.get.id"></a>**`id`** (string). The mod's identifier.

  Returns: [trx.mods.Mod](#mods.Mod). The mod. An unknown identifier is an error.

  Example:
  ```lua
  local bfg = trx.mods.get("bfg")
  ```
