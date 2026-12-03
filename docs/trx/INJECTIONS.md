---
title: Injections and mods
order: 15
---

# Injections and mods

An *injection* is a mod that the engine applies to level data when a level
loads. A mod fixes or extends the data of the base game in a way that stays
compatible with custom levels, unless you replace the same data in your own
WAD.

A mod is a folder, or a `.zip` file of that folder, with a `mod.txt` in it.
Most builders only need mods for the "default TRX assets" (extra Lara
animations, extended fonts, PDA model, etc).

> [!NOTE]
> Injections that Tomb Editor embeds in a compiled level file still load. TRX
> does not read standalone `.bin` injection files any more. See
> [What changed for builders who shipped `.bin` files](#what-changed-for-builders-who-shipped-bin-files).

## What a mod folder holds

```
my_mod/
├── mod.txt            the calls of the mod
├── room_edits.txt     more calls, read with include("room_edits.txt")
├── frames.txt         anim_frame calls, read with include("frames.txt")
├── content.wad2       models, statics and sprites, saved by WadTool 2
├── textures/          .png images that texture_edit calls name
├── samples/           .wav sounds that sample calls name
└── demo_data.bin      a small blob of record data that a call names
```

A file name in a call is relative to the mod folder, also in a file that
`include` reads. A zip needs `mod.txt` at its top level. A mod needs only the
files that its `mod.txt` names.

## Where TRX finds mods

All mods are in one `mods` folder, one folder for each mod:

```
mods/
├── atlantis_textures/     a mod for one game
│   ├── mod.txt
│   └── content.wad2
└── texture_fixes/         a mod for several games
    ├── mod.txt
    ├── tr1/
    │   ├── caves.txt
    │   └── caves/
    └── tr2/
        └── wall.txt
```

TRX finds a mod by its id. It looks in this order:

1. `games/<game>/mods`, the mods of a custom level or of an expansion.
2. `games/<base game>/mods`, the mods of the game that the game extends.
3. `mods` beside the engine, the mods that come with TRX.

If two folders have a mod with the same id, TRX uses the first one. Thus a
mod in `games/<game>/mods` with the id of a mod that comes with TRX replaces
all of that mod, for every level. To add one fix, give the new mod a new id.

On a level, the mods load in the reverse order of the folders: first the
mods that come with TRX, then the mods of the base game, then the mods of the
game. In one folder, the mods load in the order of their ids. A mod with
`requires` loads after the mod that it requires. A mod that replaces a mod
of TRX loads after all the mods that come with TRX, not in the position of
the mod that it replaces.

## How a mod is configured (gameflow)

Gameflow JSON supports mods in two places:

- **Global injections**: applied to all levels.
- **Per-level injections**: applied only for that level, optionally inheriting global injections.

By default, injections defined in the global gameflow are applied to every
level. If a level defines its own injections, those are merged with the global
set when the level loads.

Individual levels can set `inherit_injections` to `false`. In that case, global
injections are not used. If such a level defines its own `injections`, only
those are applied; if it defines none, nothing is injected.

Each entry is the id of a mod:

```json5
{
  // global
  "injections": [
    "lara_extra",
    "font"
  ],

  "levels": [
    {
      "path": "data/levels/MY_LEVEL.TR2",
      "inherit_injections": true,
      "injections": [
        "pda_model"
      ]
    }
  ]
}
```

A mod can also name the levels it applies to with `level` sections, so that
the gameflow does not list it. See [Level sections](#level-sections).

> [!WARNING]
> If you **import** the assets into your level WAD (see below), you should then
> **remove** the corresponding mod from gameflow to avoid
> double-applying/replacing data!

> [!NOTE]
> The gameflow ignores referenced mods that do not exist, but it's best
> practice to remove references to keep gameflow clean.

## The mod.txt file

A `mod.txt` holds one call on each line:

```
id("my_mod")
title("My mod")
create_item(atlantean_ground, name=my_mummy, room=25, x=43520, y=-4096, z=34304)
```

- An argument is positional or `key=value`. Positional arguments come first.
- A value is a `"string"`, an integer in decimal or `0x` hexadecimal, or a bare
  name made of letters, digits and any of `_:.`.
- A slot is an integer or a name from the catalog of the game.
- A `#` starts a comment.
- A line break inside the parentheses or brackets of a call continues the
  call.
- A list is `[1, 2, 3]`. A nested call is `kind(key=value)`.

TRX reports an unknown call, an unknown argument, a value of the wrong type
and a missing argument with the file, the line and the column.

### Identity and loading

```
id("my_mod")                       # the name the gameflow lists
title("My mod")                    # a name for people; the engine does not use it
requires("flames")                 # loads after the mod "flames"
include("room_edits.txt")          # reads the calls of another file here
```

### Settings

```
option(visuals.my_fix, type=bool, default=true, tab=gameplay_fixes, before=visuals.fix_texture_issues)
option(visuals.my_level, type=int, default=2, min=1, max=3)
option(visuals.my_water, type=enum, default=pc, values=[pc, ps1])
when(visuals.fix_texture_issues)   # the whole mod is on while the setting is on
unless(visuals.fix_animated_sprites)  # the whole mod is off while the setting is on
when(visuals.my_water=ps1)         # the whole mod is on while the setting is ps1
```

`option` adds a setting to the settings menu. `tab`, `before` and `after` say
where its row goes. `when` and `unless` take a boolean setting of the game or
of another mod, or an `enum` setting and one of its values. The mod loads only
while all of its `when` and `unless` calls hold.

The type of a setting is `bool`, `int` or `enum`. An `int` setting can have
`min` and `max`, and its default must be in that range. Its values are 32-bit
integers. An `enum` setting must have `values`, and its default must be
one of them. `when` and `unless` cannot test an `int` setting.

A mod with `game` sections declares its settings only in the games that it
has a section for.

Calls that change the level also take `when=` and `unless=`. Each one names a
setting or a list of settings. An `enum` setting takes its value after `=`,
such as `when=visuals.my_water=ps1` or `unless=[visuals.my_fix,
visuals.my_water=pc]`. Such a call applies only while all of its own `when`
and `unless` hold, and all of those of the mod hold too. These calls are
`create_item`, `trigger`, `insert`, `append`, `static`, `sprite_sequence`,
`sample` and the edits to level data. A call with `when=` or `unless=` keeps
its place among the other calls: the edits apply in the order of the file.
In one section, all the calls that add vertices,
faces, sprites or statics to one room must have the same `when=` and
`unless=`, with no call of other gates between them. If they do not, the mod
does not compile.

```
floor_edit(room=4, x=1, z=2, fixes=[room_properties(flags=64, reverb=0, flip_group=255)], when=visuals.my_fix)
sample("save.wav", id=342, volume=9728, chance=0, pitch=0, range=10, characteristics=4, unless=[visuals.my_fix, visuals.fix_texture_issues])
```

A setting that does not exist, or a value that the setting does not have, is
an error, and the mod does not load. If the setting is from another mod, add
`requires` for that mod. The log then says when that mod is not installed.

### Level sections

A mod applies to all levels, unless it has `level` calls. The calls before the
first `level` call apply to every level. Each `level` call opens a section.
The calls that follow it apply to the level with that file name and that
structure hash.

```
id("atlantis_textures")
when(visuals.fix_texture_issues)
level("level10b.phd", hash=0x3cc48210b66d5ad2)

static("content.wad2", slot=17)
texture_edit(page=6, x=144, y=0, width=1, height=96, pixels="textures/overwrite_0000.png")
```

`level` calls in a row open one section. The calls that follow apply to each
level that these calls name. A level with the same file name and other content
has another hash, so the section does not apply to it.

TRX writes the structure hash of each level to its log when the level loads,
on a line that starts with `structure hash`. When a level has the file name of
a section but another hash, TRX skips the section and writes a warning to the
log.

The hash is not 0. To turn a section off, put `disabled("reason")` in it. A
`level` call of such a section can leave out the hash. `disabled` before the
first `level` call turns the whole mod off.

```
level("cut1.phd")
disabled("the structure hash of cut1.phd is not known")
```

### Game sections

A mod can hold content for more than one game. `game(tr1)` opens a game
section. The calls that follow it apply only in that game, up to the next
`game` call. The calls before the first `game` call apply in every game. The
games are `tr1`, `tr2`, `tr3` and `tr4`. An expansion, such as Unfinished
Business, uses the section of its base game; its `level` calls tell it apart.

```
id("my_fix")
when(visuals.fix_texture_issues)

game(tr1)
include("tr1/caves.txt")

game(tr2)
include("tr2/wall.txt")
```

Put the files of each game in a folder with the name of the game, such as
`tr1/`. Then the files of different games do not mix. `game` calls go only in
`mod.txt`, not in a file that `include` reads.

The calls of a game section before its first `level` call apply to every level
of that game. TRX does not check the calls of other games, and does not read
the files that they include. A name from the catalog must be in the catalog of
the game of the section. If it is not, the error names that game.

A mod whose `game` calls all name other games does nothing in the running
game. Its settings do not show, and its status is "not for this game".

### Scripts

```
script("init.lua")
```

`script` names a Lua script of the mod. The script runs once, when the game
starts, after the scripts of the `scripts` folder. The scripts of all mods run
in the load order of the mods. In the script, `require(".weapon")` reads
`weapon.lua` from the folder of the mod. The name of the script cannot leave
the folder of the mod: it cannot start with `/` or a drive, or hold `..`.

The scripts of a mod run when the mod is for the running game, is not
disabled, has no error, and every mod that it requires can run too. Settings do
not stop a script, and the gameflow does not have to name the mod. A script
that must follow a setting reads it, and listens for its changes.

A script that stops with an error makes its mod fail, and the content of the
mod does not load. What the script did before the error stays until the game
restarts, such as the weapons that it declared, the signals that it listens
to and the text that it added. After you fix the script, restart the game.

`script` goes before the first `level` call of the mod or of a game section. A
`.zip` mod cannot have scripts.

The menus are mods with scripts. The `ring` mod adds the inventory ring and
the Menu system setting, `ui.menu_system`. The `flat` mod adds the flat menu
of TR4. A mod script adds a menu that the setting can pick:

```lua
require("common.ui.menu").provide("my_menu", { open = screen.open })
```

`open` gets the context of the menu screen and returns the layer it opens,
or `nil` to let another menu open. When the picked menu is not installed,
another menu opens and the log tells which one. A menu without `open`, or with
an id that another menu has, is an error.

### Shaders

```
shader(post_color, "tint.glsl", order=10)
```

`shader` adds GLSL code to a hook of the shipped shaders. The first argument
names the hook. The second names a file of the mod. TRX has one hook:

| Hook | Where | The code reads and changes |
| --- | --- | --- |
| `post_color` | Each pixel of the scene, after the palette and the dithering | `color`, a `vec3`. `texel` is the position of the pixel in the scene texture `uTex0`. |

The file holds GLSL statements, not functions. TRX puts the code of each mod
in a block of its own, in the order of `order`: lower first, and the load
order for the same `order`. The default is 0. For example, `tint.glsl` can
hold one line:

```glsl
color.r = min(color.r * 1.25, 1.0);
```

An `#include` line in the file reads from the folder of the mod. The names of
the file and of the files that it includes cannot leave the folder of the mod.
The included text goes in the block of the code too, so it cannot add
functions.

`shader` takes `when=` and `unless=`. A setting that turns the code on or off
takes effect at once. If the code does not compile, the scene draws without
the code of that `shader` call, and the log gives the first line of the
compiler output. The rest of the mod still loads, and its status gives the
error. `shader` goes before the first `level` call. A `.zip` mod cannot have
shaders.

### Errors and status

An error in a mod.txt or in a file that it includes names the mod, the file, the
line and the column, such as `my_mod/mod.txt:12:1`. A key that a call does not
have is an error. A name with a namespace, such as `tr1:new_item`, is new only
in the `as` argument of `append` and of `sample`, and a mod can add it once.
The `id` argument of `sample` names a sample that exists, and the calls for one
new name must follow each other. Any other name that is not in the catalog is
an error.

```
sample("save.wav", as=tr1:save_crystal, volume=9728, chance=0, pitch=0, range=10, characteristics=4)
sample("save2.wav", id=tr1:save_crystal, volume=9728, chance=0, pitch=0, range=10, characteristics=4)
```

A mod with an error does not load, and the log says why. For each mod, TRX
also keeps a status: loaded, failed, skipped because the level changed,
disabled, turned off by a setting, or not for this game.

### Models, statics, sprites and sounds

These calls read a `.wad2` file. `slot` is the slot of the moveable, static or
sprite sequence in the file. `as` is the slot or the name that it takes in the
level.

```
insert("content.wad2", slot=83)                  # replaces the meshes of an object that the level has
append("content.wad2", slot=0, as=lara)          # adds the object as lara
append("content.wad2", slot=329, as=400)         # adds the object in slot 400
static("content.wad2", slot=31)                  # adds a static object
sprite_sequence("content.wad2", slot=535, as=pickup_aid)
sprite_sequence("content.wad2", slot=0, as=alphabet, kind=static2d)
sample("samples/0000.wav", id=342, volume=4915, chance=0, pitch=0, range=10, characteristics=24580)
```

### Items and triggers

```
create_item(atlantean_ground, name=my_mummy, room=25, x=43520, y=-4096, z=34304, flags=0x100)
trigger(room=20, x=3, z=8, item=my_mummy)
```

`create_item` also takes `angle` and `shade`. `trigger` also takes `mask`,
`timer` and `one_shot`.

### Edits to level data

Each of these calls writes one record. Its arguments are the fields of the
record. An argument uses the same word for the same thing in each call: `room`
is a room, `object` is an object of the level, `item` is an item, `anim` is an
animation, `frame` is a frame, `mesh` is a mesh, `static_mesh` is a static
mesh of a room, `face` is a face and `effect` is the sound or the effect that
an animation command plays. An edit that does not use the face type of a room
takes no `face_type`. A prefix tells two
objects of one call apart, as in `base_object` and `target_object`.

```
floor_edit(room=21, x=3, z=5, fixes=[trig_item(object=0, room=21, x=49664, y=-18688, z=51712, angle=16384, intensity=-1, flags=0, name="t:0_r:21_x:49664_y:-18688_z:51712")])
item_pos_edit(item=0, angle=-23312, x=36668, y=4864, z=63180, room=5)
texture_edit(page=1, x=192, y=192, width=64, height=64, pixels="textures/overwrite_0000.png")
reface(room=30, face_type=textured_quad, target_face=14, source_room=30, source_face_type=textured_quad, source_face=1)
```

The other calls of this kind are `camera_edit`, `mesh_edit`, `mesh_face_edit`,
`object_3d_edit`, `frame_edit`, `frame_replace`, `vis_portal_edit`,
`sprite_edit`, `object_type_edit`, `object_link_edit`, `item_flag_edit`,
`anim_edit`, `anim_texture`, `anim_texture_add`, `cinematic_frame`,
`palette_entry` and `demo_data`. The room calls are
`move_face`, `move_vertex`, `rotate_face`, `add_face`, `add_vertex`,
`add_sprite`, `add_static3d`, `static3d`, `set_vertex_flags`,
`set_double_sided` and `set_ps1_semi_transparent`.

`set_ps1_semi_transparent`, `set_double_sided` and `rotate_face` take
`faces`, a list of faces, in place of `face`. `reface` takes `target_faces` in
place of `target_face`. The call then writes one record for each face of the
list. A long list can continue on the next lines.

```
set_ps1_semi_transparent(room=13, face_type=textured_quad, faces=[90, 95, 99], semi_transparent=1)
```

`mesh_edit` needs only `object` and `mesh`. `centre` and `coll_radius` are 0
when a call leaves them out, and `face_edits`, `vertex_edits` and
`face_effects` are empty.

```
mesh_edit(object=133, mesh=0, vertex_edits=[vertex_edit(index=1, change=[-2, 0, 0])])
```

`face_type` and `source_face_type` take the name of the face type:
`textured_quad`, `textured_triangle`, `coloured_quad` or `coloured_triangle`.
A room `add_face` takes no `face_type`. Four vertices make a quad and three
vertices make a triangle.

```
add_face(room=9, source_room=9, source_face=68, vertices=[66, 65, 63, 64])
```

TRX counts the vertices, faces, sprites and statics that `add_vertex`,
`add_face`, `add_sprite` and `add_static3d` add to each room, and makes space
for them when the level loads. The `sector_extension` fix of `floor_edit` adds
sectors to a room in the same way.

`anim_command_edit` replaces the commands of one animation. `commands` is the
list of the new commands. The commands are `move_origin`, `jump_velocity`,
`attack_ready`, `deactivate`, `sound_fx` and `effect`. An empty list removes
all the commands of the animation. Put each command on its own line when
there are three or more.

```
anim_command_edit(object=57, anim=3, commands=[sound_fx(frame=2, effect=162, environment=land)])
anim_command_edit(object=0, anim=224, commands=[
    move_origin(x=0, y=0, z=-1024),
    jump_velocity(fall_speed=-40, speed=20),
    effect(frame=4, effect=3, fx_type=0x4000),
])
```

The `frame` of `sound_fx` and `effect` counts from the first frame of the
animation: frame 0 is the first frame. `environment` is `all`, `land` or
`water`, and is `all` where the command does not give it.

A keyframe has a call of its own. One call writes one frame.

```
anim_frame(object=181, anim=0, bounds=[-90, 90, -300, 0, -90, 90], offset=[0, -10, 0], mesh_rots=[4096, 8192])
```

`anim_frame` calls of one animation follow each other, and they
replace the frames of that animation. `bounds` holds the minimum and maximum of
x, y and z, in that order. `mesh_rots` holds the rotation words of the meshes
as the level stores them. A TR1 frame also has `mesh_count`, the number of
meshes, before the rotations.

A call can name a small `.bin` file in place of its records. The file holds
the fields of each record in order as little-endian integers, with nothing
around them. Only records made of integers, and lists of 32-bit words such as
`demo_data`, can be read this way.

```
demo_data("demo_data.bin")
cinematic_frame("cinematic_frames.bin")
```

## Making a .wad2 file in WadTool 2

A mod takes its models, statics and sprites from a `.wad2` file that WadTool 2
saves.

1. Open WadTool 2, and open the `.wad2` file that has the objects, or make a
   new one.
2. Import the objects you need, or move them from the source `.wad2` file.
3. Set the game version of the wad to the game that the mod is for.
4. Note the id of each moveable, static object and sprite sequence.
5. Save the file in the mod folder, for example as `content.wad2`.
6. Name each object in `mod.txt`, with its id as the `slot`.

TRX makes the tables that a `.wad2` file does not hold, as Tomb Editor does:
texture pages, object textures, mesh pointers, and the offsets of animations,
frames, commands and bones. It reads these parts of the file:

- meshes, with textured and coloured faces;
- bones, animations, state changes and animation commands;
- static objects, with their boxes;
- sprites and sprite sequences;
- texture pages up to 256x256 pixels, and sets of animated textures that play
  as frames.

TRX leaves out sets of animated textures of other types, and sets that no
polygon uses.

## What changed for builders who shipped `.bin` files

TRX does not load a standalone `.bin` injection file. When a level lists one,
the game logs an error that names the file, and the file does not apply.

To keep the content of a `.bin` file:

1. Make a mod folder with the id of the file, without `.bin`, in the `mods`
   folder of the game.
2. Put the models, statics and sprites in a `.wad2` file, and name them with
   `insert`, `append`, `static` and `sprite_sequence` calls.
3. Write the other content of the file as calls in `mod.txt`.
4. List the id of the mod in the gameflow, in place of the path of the `.bin`
   file.

The exporter of TRXInjectionTool reads a `.bin` file and writes the mod folder
for the files that hold models, statics, sprites and sounds only. Other
content needs calls written by hand.

Injections that Tomb Editor embeds in a compiled level file load as before.

## Builder workflow: keep the mod, or bake into your WAD

You can handle TRX default assets in two ways:

1. **Keep using injections** (recommended for most cases):
   ship the mod folders and reference them in gameflow.
2. **Bake assets into your WAD**:
   import the provided assets into your level's WAD, then remove the related
   mod references from gameflow.

### Common steps for importing TRX assets into your WAD (WadTool)

1. Open your level's WAD in **WadTool**.
2. Open the extracted `.wad2` file for the applicable game as the **source level** in WadTool.
3. Move the required assets from the source to the destination, replacing the existing ones.
4. Follow any asset-specific notes in the table below.
5. Update your gameflow to remove references to the asset's mod.

TRX provides asset packs intended for WadTool import:

- [TR1 Assets Pack](https://lostartefacts.dev/pub/tr1-assets.zip)
- [TR2 Assets Pack](https://lostartefacts.dev/pub/tr2-assets.zip)
- [TR3 Assets Pack](https://lostartefacts.dev/pub/tr3-assets.zip)

The zips also include Tomb Editor catalogs (`Moveables.xml` /
`SpriteSequences.xml`) so TRX object names show up (and to enable cross-game
placements like TR2 guns in TR1 levels). See the README inside the zip for
details.

## Builder note on custom levels

Custom levels should generally not rely on injections for correctness; instead,
provide data that is already correct and consistent.

Note, however, that the mods that relate to Lara can work in custom levels
that do not modify Lara's default mesh structure or animations. These mods
are based on the original Lara model.

If you remove the `lara_animations` or `lara_extra` mods, import
the relevant objects into your WAD from the assets list above. If you do not
wish to use certain animations, enforce and/or hide the corresponding config
options.

Some of Lara's default animations must be configured in a specific way - for
example, to enable TR1-style jumping in TR3 levels using the correct state
changes that the engine expects. It is therefore important that Lara is set up
correctly, whether you use the mods or the WAD import approach.

## Default mods (reference)

TRX ships these mods in `data/trx/ship/mods`. A mod whose id starts with a
level name is for specific original levels. Remove such a mod from the gameflow
of a custom level, unless you know what it changes. A mod with a setting loads
only while that setting is on. A setting with "not" before it must be off.

| Mod | Title | Games | Setting |
| --- | --- | --- | --- |
| `alarm_sfx` |  | TR3 |  |
| `aldwych_demo` |  | TR3 |  |
| `aldwych_pickup_meshes` |  | TR3 |  |
| `animating_bounds` | Animating bounds | TR3, TR4 |  |
| `antarc_airlock` |  | TR3 |  |
| `antarc_door134_frames` |  | TR3 |  |
| `antarc_sky` |  | TR3 |  |
| `antarc_textures` |  | TR3 | `visuals.fix_texture_issues` |
| `antarc_wheel_frames` |  | TR3 |  |
| `area51_sky` |  | TR3 |  |
| `atlantis_door_sfx` |  | TR1 |  |
| `atlantis_textures` |  | TR1 | `visuals.fix_texture_issues` |
| `barkhang_pickup_meshes` |  | TR2 |  |
| `barkhang_sfx` |  | TR2 |  |
| `barkhang_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `bartoli_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `bat_sprites` |  | TR3 |  |
| `bfg` | BFG9000 | TR1, TR2, TR3, TR4 |  |
| `binoculars` |  | TR1, TR2, TR3 |  |
| `boat_bits` |  | TR2 |  |
| `boat_sfx` |  | TR2 |  |
| `breakable_tile_sfx` |  | TR2 |  |
| `bubbles` |  | TR1 | `visuals.fix_texture_issues` |
| `burial_textures` |  | TR4 | `visuals.fix_texture_issues` |
| `cameras` | Camera fixes | TR1, TR2 |  |
| `cat_textures` |  | TR1 | `visuals.fix_texture_issues` |
| `cavern_door131_frames` |  | TR3 |  |
| `cavern_sky` |  | TR3 |  |
| `cistern_plants` |  | TR1 | not `visuals.fix_animated_sprites` |
| `cistern_skybox` |  | TR1 |  |
| `city_textures` |  | TR3 | `visuals.fix_texture_issues` |
| `cliff_door132_frames` |  | TR3 |  |
| `coastal_airlock` |  | TR3 |  |
| `coastal_sky` |  | TR3 |  |
| `coastal_spike_sfx` |  | TR3 |  |
| `coastal_wheel_frames` |  | TR3 |  |
| `coldwar_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `colosseum_skybox` |  | TR1 |  |
| `common_pickup_meshes` |  | TR2, TR3 |  |
| `common_pickup_meshes_gm` |  | TR2 |  |
| `compound_cine` |  | TR3 |  |
| `controls_models` |  | TR1, TR2, TR3, TR4 |  |
| `crash_pickup_meshes` |  | TR3 |  |
| `crash_sky` |  | TR3 |  |
| `crystal` | Save crystal | TR1, TR2, TR3 |  |
| `crystal_items` | PS1 crystals | TR1, TR2, TR3 |  |
| `cut11_setup` |  | TR3 |  |
| `cut12_setup` |  | TR3 |  |
| `cut1_setup` |  | TR1, TR3 |  |
| `cut2_setup` |  | TR1, TR2, TR3 |  |
| `cut3_gunflash` |  | TR2 |  |
| `cut3_setup` |  | TR1, TR2, TR3 |  |
| `cut3_textures` |  | TR1, TR2 | `visuals.fix_texture_issues` |
| `cut4_setup` |  | TR1, TR2, TR3 |  |
| `cut4_textures` |  | TR1, TR2 | `visuals.fix_texture_issues` |
| `cut5_setup` |  | TR3 |  |
| `cut5_textures` |  | TR3 | `visuals.fix_texture_issues` |
| `cut6_setup` |  | TR3 |  |
| `cut7_setup` |  | TR3 |  |
| `cut8_setup` |  | TR3 |  |
| `cut9_setup` |  | TR3 |  |
| `dagger_sprite` |  | TR2 |  |
| `deck_pickup_meshes` |  | TR2 |  |
| `deck_plants` |  | TR2 | `visuals.fix_animated_sprites` |
| `detonator_lights` |  | TR2 |  |
| `diving_pickup_meshes` |  | TR2 |  |
| `diving_sfx` |  | TR2 |  |
| `diving_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `door106_sfx` |  | TR2 |  |
| `door107_sfx` |  | TR2 |  |
| `door108_sfx` |  | TR2 |  |
| `door110_sfx` |  | TR2 |  |
| `door111_sfx` |  | TR2 |  |
| `door58_frames` |  | TR1 |  |
| `door59_frames` |  | TR1 |  |
| `door59_sfx` |  | TR1 |  |
| `door60_frames` |  | TR1 |  |
| `door61_sfx` |  | TR1 |  |
| `drill_collision` |  | TR3 |  |
| `egypt_textures` |  | TR1 | `visuals.fix_texture_issues` |
| `explosion` |  | TR1, TR2 |  |
| `fathoms_goon_sfx` |  | TR2 |  |
| `fathoms_plants` |  | TR2 | `visuals.fix_animated_sprites` |
| `fish_sprites` |  | TR3 |  |
| `flames` | Flames | TR3 |  |
| `flat` | Flat menu | TR1, TR2, TR3, TR4 | `ui.menu_system` is `flat` |
| `flamethrower_sfx` |  | TR3 | `audio.enable_ps1_sfx` |
| `floating_item_sprites` |  | TR2 |  |
| `floating_pickup_meshes` |  | TR2 |  |
| `floating_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `floor_data` | Floor data | TR3 |  |
| `floor_data_fixes` | Floor data fixes | TR1, TR2, TR3, TR4 | `gameplay.fix_floor_data_issues` |
| `folly_pickup_meshes` |  | TR1 |  |
| `font` |  | TR1, TR2, TR3, TR4 |  |
| `fools_pickup_meshes` |  | TR2 |  |
| `furnace_pickup_meshes` |  | TR2 |  |
| `ganges_demo` |  | TR3 |  |
| `ganges_door131_frames` |  | TR3 |  |
| `globe_model` |  | TR3 |  |
| `guardian_death_commands` |  | TR2 |  |
| `guide_gun` |  | TR4 |  |
| `gun_glow` |  | TR1 |  |
| `gym_sfx` |  | TR2 |  |
| `gym_sky` |  | TR3 |  |
| `gym_textures` |  | TR2, TR3 | `visuals.fix_texture_issues` |
| `hiss_sfx` |  | TR3 |  |
| `house_sfx` |  | TR2 |  |
| `house_shower_frames` |  | TR2 |  |
| `house_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `hypostyle_jeep` |  | TR4 | `visuals.fix_texture_issues` |
| `india_sky` |  | TR3 |  |
| `infada_meshes` |  | TR3 |  |
| `inv_background` |  | TR1, TR2, TR3 |  |
| `inventory_models` |  | TR4 |  |
| `item_rotation_fixes` | Item rotation fixes | TR1, TR2, TR3 | `visuals.fix_item_rots` |
| `item_sprites` |  | TR1 |  |
| `jungle_textures` |  | TR3 | `visuals.fix_texture_issues` |
| `khamoon_mummy` | PS1 mummy in City of Khamoon | TR1 | `gameplay.restore_ps1_enemies` |
| `khamoon_textures` |  | TR1 | `visuals.fix_texture_issues` |
| `lair_bartolipos` |  | TR2 |  |
| `lair_item_sprites` |  | TR2 |  |
| `lara_animations` |  | TR1, TR2, TR3, TR4 |  |
| `lara_extra` |  | TR1, TR2, TR3 |  |
| `lara_feet_sfx` |  | TR1 |  |
| `lara_guns` |  | TR1, TR2, TR3 |  |
| `lara_gym_guns` |  | TR1, TR2, TR3 |  |
| `lara_house_guns` |  | TR2 |  |
| `lara_outfits` |  | TR1, TR2, TR3, TR4 |  |
| `lara_rifle_sfx` |  | TR2, TR3 |  |
| `lara_vegas_guns` |  | TR2 |  |
| `living_deck_goon_sfx` |  | TR2 |  |
| `living_pickup_meshes` |  | TR2 |  |
| `living_sfx` |  | TR2 |  |
| `london_sky` |  | TR3 |  |
| `loose_boards_sfx` |  | TR2 |  |
| `luds_diver_animation` |  | TR3 |  |
| `madubu_spike_sfx` |  | TR3 |  |
| `mastabas_torch` |  | TR4 |  |
| `menu_artefacts` |  | TR3 |  |
| `menu_artefacts_london` |  | TR3 |  |
| `mesh_fixes` | Mesh fixes | TR1 |  |
| `mines_door_sfx` |  | TR1 |  |
| `mines_pushblocks` |  | TR1 |  |
| `mines_textures` |  | TR3 | `visuals.fix_texture_issues` |
| `misc_sprites` |  | TR1, TR2, TR3 |  |
| `music_tracks` | Music tracks | TR2 |  |
| `nevada_demo` |  | TR3 |  |
| `nevada_door132_frames` |  | TR3 |  |
| `nevada_sky` |  | TR3 |  |
| `obelisk_skybox` |  | TR1 |  |
| `object_types` | Object types | TR2, TR3, TR4 |  |
| `opera_sfx` |  | TR2 |  |
| `opera_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `ora_dagger_bounds` | Ora Dagger bounds | TR3 |  |
| `panther_sfx` |  | TR1 |  |
| `patrol_routes` | Patrol routes | TR3 |  |
| `pda_model` |  | TR1, TR2, TR3 |  |
| `photo` |  | TR1, TR2 |  |
| `pickup_aid` |  | TR1, TR2, TR3, TR4 |  |
| `pipeman_sfx` |  | TR3 |  |
| `portcullis_sfx` |  | TR2 |  |
| `ps1_blend` | PS1 blending | TR1, TR2 |  |
| `qualopec_door_sfx` |  | TR1 |  |
| `qualopec_textures` |  | TR1 | `visuals.fix_texture_issues` |
| `rapids_sky` |  | TR3 |  |
| `rig_pickup_meshes` |  | TR2 |  |
| `rig_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `ring` | Inventory ring | TR1, TR2, TR3, TR4 |  |
| `sanctuary_scion` |  | TR1 |  |
| `scion_alignment` |  | TR1 |  |
| `scion_collision` |  | TR1 |  |
| `scotland_sky` |  | TR3 |  |
| `scuba_sfx` |  | TR2 |  |
| `seaweed_collision` |  | TR2 |  |
| `secret_models_gm` |  | TR2 |  |
| `secret_models_og` |  | TR2 |  |
| `secret_triggers` | Secret triggers | TR2 |  |
| `semerkhet_bolt` |  | TR4 |  |
| `shadow_sprite` |  | TR4 |  |
| `shark_sfx` |  | TR2 |  |
| `shell_casings` |  | TR4 |  |
| `shimmy_sfx` |  | TR1 | `audio.enable_ps1_sfx` |
| `skate_kid_sfx` |  | TR1 |  |
| `sparks_gfx` |  | TR1, TR2, TR3, TR4 |  |
| `sprite_alignment` |  | TR1 |  |
| `stpaul_textures` |  | TR3 | `visuals.fix_texture_issues` |
| `texture_fixes` | Texture fixes | TR1, TR2, TR3, TR4 | `visuals.fix_texture_issues` |
| `tibet_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `tihocan_skybox` |  | TR1 |  |
| `tinnos_cameras` |  | TR3 |  |
| `tinnos_textures` |  | TR3 | `visuals.fix_texture_issues` |
| `title_textures` |  | TR4 | `visuals.fix_texture_issues` |
| `train_speed` | Train speed | TR3 |  |
| `undersea_animating_ext` |  | TR3 |  |
| `undersea_pickup_meshes` |  | TR3 |  |
| `undersea_wheel_frames` |  | TR3 |  |
| `uw_switch_sfx` |  | TR1 |  |
| `uzi_sfx` |  | TR1 | `audio.enable_ps1_sfx` |
| `valley_skybox` |  | TR1 |  |
| `vegas_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `venice_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `vilcabamba_door_sfx` |  | TR1 |  |
| `vilcabamba_textures` |  | TR1 | `visuals.fix_texture_issues` |
| `wall_switch_sfx` |  | TR1, TR2 |  |
| `water_sfx` |  | TR3 |  |
| `willsden_heli` |  | TR3 |  |
| `winston_model` |  | TR1, TR2, TR3 |  |
| `wreck_goon_sfx` |  | TR2 |  |
| `wreck_pickup_meshes` |  | TR2 |  |
| `wreck_plants` |  | TR2 | `visuals.fix_animated_sprites` |
| `xian_pickup_meshes` |  | TR2 |  |
| `xian_sfx` |  | TR2 |  |
| `xian_textures` |  | TR2 | `visuals.fix_texture_issues` |
| `zoo_textures` |  | TR3 | `visuals.fix_texture_issues` |
