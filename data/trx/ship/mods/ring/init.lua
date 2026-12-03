-- Adds the inventory ring to the menus that the setting ui.menu_system picks
-- from. The ring also draws what another menu leaves to it.

local screen = require(".screen")

-- Written out in full because the scanner that carries these into the
-- shipped strings reads a key only where it is a literal.
trx.locale.declare({
  ["settings/ui.menu_system/title"] = "Menu system",
  ["settings/ui.menu_system/description"] = "How the game shows its menus. "
    .. "Ring shows what Lara carries on a ring that turns, as in TR1 to TR3. "
    .. "Flat shows it in a row across the screen with a list of what can be "
    .. "done with it, as in the original TR4.",
  ["settings/ui.menu_system/values/ring"] = "Ring",
  ["settings/ui.menu_system/values/flat"] = "Flat",
})

screen.setup()
require("common.ui.menu").provide("ring", { open = screen.open })
