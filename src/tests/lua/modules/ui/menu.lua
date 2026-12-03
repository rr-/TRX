-- The menu that the setting ui.menu_system picks, and what opens when the
-- picked menu is not installed.

local h = require("harness")
local test = h.test

local menu = require("common.ui.menu")

local MENU = trx.ui.Screen.MENU
local MenuMode = trx.ui.MenuMode

local logged = {}
local function log(message)
  logged[#logged + 1] = message
end
trx.log.warn = log
trx.log.error = log

-- The ring draws only the entries declared to it.
require("common.ui.ring.entries").declare({
  object_id = trx.catalog.key(
    trx.catalog.Context.OBJECTS,
    trx.catalog.objects.COMPASS_OPTION
  ),
  inv_pos = 0,
})

trx.config.declare({
  key = "ui.menu_system",
  kind = "dynamic_enum",
  values = { "ring", "flat" },
  default = "ring",
})
menu.setup()

local function close()
  fake.release(MENU)
  fake.take_choice(MENU)
  fake.release_all()
  assert(trx.ui.layers.count() == 0, "a layer outlived the menu")
end

test("with no menu installed, the menu reports an error", function()
  logged = {}
  assert(not fake.offer(MENU, { mode = MenuMode.GAME }), "a menu opened")
  assert(#logged == 1, "no error was reported")
  assert(logged[1]:find("no menu is installed", 1, true), logged[1])
  close()
end)

test("another menu opens when the picked one is not installed", function()
  h.run_mod("ring")
  trx.config.set("ui.menu_system", "flat")
  trx.inventory.give(trx.catalog.objects.COMPASS_OPTION)
  logged = {}
  assert(fake.offer(MENU, { mode = MenuMode.GAME }), "no menu opened")
  assert(menu.current().id == "ring", "the ring did not open")
  assert(#logged == 1, "the missing menu was not reported")
  assert(logged[1]:find("menu flat is not installed", 1, true), logged[1])
  close()
end)

test("the frames show with a menu that does not hide them", function()
  assert(trx.ui.frames_shown, "the frames are hidden")
end)

test("a menu without an open function is rejected", function()
  local ok, message = pcall(menu.provide, "empty", {})
  assert(not ok, "the menu was provided")
  assert(message:find("menu 'empty' has no open function", 1, true), message)
end)

test("a menu provided twice is rejected", function()
  local ok, message = pcall(menu.provide, "ring", { open = function() end })
  assert(not ok, "the menu was provided twice")
  assert(message:find("menu 'ring' is provided twice", 1, true), message)
end)

return h.report()
