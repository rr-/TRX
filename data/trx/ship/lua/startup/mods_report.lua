-- Reports the hidden mods that do not apply because a mod they require is
-- missing, and why it is missing. The player sees no switch for a hidden
-- mod, so the console is the only place that says why it does nothing.

trx.locale.declare({
  ["console/mods/missing/not_installed"] = "Without the mod %s, which is not installed, these mods do not apply: %s",
  ["console/mods/missing/switched_off"] = "Without the mod %s, which is switched off, these mods do not apply: %s",
  ["console/mods/missing/lacks_requirement"] = "Without the mod %s, which does not apply either, these mods do not apply: %s",
  ["console/mods/missing/cycle"] = "Without the mod %s, which is in a cycle of requirements, these mods do not apply: %s",
  ["console/mods/missing/hidden_with_setting"] = "Without the mod %s, which is hidden but calls setting() in mod.txt, these mods do not apply: %s",
  ["console/mods/missing/mount_failed"] = "Without the mod %s, which failed to mount, these mods do not apply: %s",
})

local Reason = trx.mods.Reason
local messages = {
  [Reason.NOT_INSTALLED] = "console/mods/missing/not_installed",
  [Reason.SWITCHED_OFF] = "console/mods/missing/switched_off",
  [Reason.LACKS_REQUIREMENT] = "console/mods/missing/lacks_requirement",
  [Reason.CYCLE] = "console/mods/missing/cycle",
  [Reason.HIDDEN_WITH_SETTING] = "console/mods/missing/hidden_with_setting",
  [Reason.MOUNT_FAILED] = "console/mods/missing/mount_failed",
}

trx.events.on_startup_end(function()
  ---@type table<string, string[]>
  local by_missing = {}
  ---@type table<string, trx.mods.Reason>
  local reasons = {}
  for _, mod in ipairs(trx.mods.list) do
    if mod.hidden and mod.missing ~= nil then
      local ids = by_missing[mod.missing] or {}
      ids[#ids + 1] = mod.id
      by_missing[mod.missing] = ids
      reasons[mod.missing] = mod.missing_reason
    end
  end
  local needed = {}
  for missing in pairs(by_missing) do
    needed[#needed + 1] = missing
  end
  table.sort(needed)
  for _, missing in ipairs(needed) do
    local ids = by_missing[missing]
    table.sort(ids)
    trx.console.log.warn(
      trx.locale.format(
        messages[reasons[missing]],
        missing,
        table.concat(ids, ", ")
      )
    )
  end
end)
