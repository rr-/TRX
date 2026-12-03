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

TRX finds a mod by its id in the `injections` folder of the game. A zip needs
`mod.txt` at its top level. A mod needs only the files that its `mod.txt`
names.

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
when(visuals.fix_texture_issues)   # the whole mod is on while the setting is on
unless(visuals.fix_animated_sprites)  # the whole mod is off while the setting is on
```

`option` adds a setting to the settings menu. `tab`, `before` and `after` say
where its row goes. `when` and `unless` take a boolean setting of the game or
of another mod.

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
on a line that starts with `structure hash`.

### Models, statics, sprites and sounds

These calls read a `.wad2` file. The `slot` is the id of the object in the
file.

```
insert("content.wad2", slot=83)                    # replaces the meshes of an object that the level has
append("content.wad2", slot=0, as=lara)            # adds the object as lara
append("content.wad2", slot=329, as=400)           # adds the object in slot 400
static("content.wad2", slot=31)                    # adds a static object
sprite_sequence("content.wad2", slot=535, as=pickup_aid)
sprite_sequence("content.wad2", slot=0, as=alphabet, kind=static2d)
sample("samples/0000.wav", id=342, volume=4915, chance=0, pitch=0, range=10, characteristics=24580)
```

### Items and triggers

```
create_item(atlantean_ground, name=my_mummy, room=25, x=43520, y=-4096, z=34304, flags=0x100)
trigger(room=20, x=3, z=8, item=my_mummy)
```

`create_item` also takes `angle`, `shade` and `when`. `trigger` also takes
`mask`, `timer`, `one_shot` and `when`. The `when` argument names a boolean
setting that turns the call on and off.

### Edits to level data

Each of these calls writes one record. Its arguments are the fields of the
record.

```
floor_edit(room_index=21, x=3, z=5, fixes=[trig_item(type=0, room=21, x=49664, y=-18688, z=51712, angle=16384, intensity=-1, flags=0, name="t:0_r:21_x:49664_y:-18688_z:51712")])
item_pos_edit(index=0, angle=-23312, x=36668, y=4864, z=63180, room=5)
texture_edit(page=1, x=192, y=192, width=64, height=64, pixels="textures/overwrite_0000.png")
anim_cmd_edit(type_id=57, anim_index=3, raw_count=3, total_count=1)
reface(room_index=30, face_type=0, target_index=14, source_room=30, source_face_type=0, source_index=1)
room_edit_meta(room_index=58, num_vertices=0, num_quads=1, num_triangles=0, num_sprites=0, num_static3_ds=0, num_sectors=0)
```

The other calls of this kind are `camera_edit`, `mesh_edit`, `mesh_face_edit`,
`object_3d_edit`, `frame_edit`, `frame_replace`, `vis_portal_edit`,
`sprite_edit`, `obj_type_edit`, `obj_link_edit`, `item_flag_edit`,
`anim_edit`, `anim_texture`, `anim_texture_add`, `cinematic_frame`,
`palette_entry`, `anim_command` and `demo_data`. The room calls are
`move_face`, `move_vertex`, `rotate_face`, `add_face`, `add_vertex`,
`add_sprite`, `add_static3d`, `static3d`, `set_vertex_flags`,
`set_double_sided` and `set_ps1_semi_transparent`.

Animation commands and keyframes have calls of their own. One call writes one
command or one frame. The calls are named after the commands of the game.

```
anim_move_origin(x=0, y=0, z=-1024)
anim_jump_velocity(fall_speed=-40, speed=20)
anim_attack_ready()
anim_deactivate()
anim_sound_fx(frame_num=2, effect_num=162, environment=land)
anim_effect(frame_num=4, effect_num=3, fx_type=0x4000)
anim_frame(model_id=181, anim_id=0, bounds=[-90, 90, -300, 0, -90, 90], offset=[0, -10, 0], mesh_rots=[4096, 8192])
```

`environment` is `all`, `land` or `water`, and is `all` where the call does not
give it. `anim_frame` calls of one animation follow each other, and they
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

1. Make a mod folder with the id of the file, without `.bin`.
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

The rule of thumb for custom levels is that if a mod id starts
with a level name, it is meant for specific original levels and should
generally be removed from your custom gameflow unless you know what you're doing.

### Core mods useful for most builders

| Mod                        | Usage    | Purpose                                                                                                                                                                                                                                                                                                                                           |
| ---                                   | ---      | ---                                                                                                                                                                                                                                                                                                                                               |
| `lara_animations`                 | TR1, TR2 | Lara animations/state/commands (jump-twist, somersault, underwater roll, wading, etc). If Lara's appearance is customised, move the source object to another slot and replace meshes manually. **TR1 only:** add `wet-feet.xml` to the sound catalogue (adds sound IDs 15 & 17) and provide the referenced wet-feet `.wav` samples (or your own). |
| `lara_guns` / `lara_gym_guns` | TR1, TR2 | In TR1, replaces Lara's fixed shotgun-torso mesh with the TR2+ approach of an independent resting gun mesh. These files also contain Lara's guns from the other games, including flares. The gym file injects all of Lara's weapons and weapon animations in the gym level (for cheats only).                                                     |
| `lara_extra`                      | TR1, TR2 | Combined object containing extra animations shared between TR1, TR2 and TR3.                                                                                                                                                                                                                                                                      |
| `lara_outfits`                    | TR1, TR2 | Contains each of Lara's outfits to offer live skin swaps in-game.                                                                                                                                                                                                                                                                                 |
| `pda_model`                       | TR1, TR2 | The original PDA model with an opening animation. Used by the Gameplay options UI.                                                                                                                                                                                                                                                                |
| `font`                            | TR1, TR2 | Replacement font sprites to support more characters than OG.                                                                                                                                                                                                                                                                                      |
| `secret_models_*`                 | TR2      | 3D models for secret pickups in OG and Golden Mask.                                                                                                                                                                                                                                                                                               |
| `bubbles`                         | TR1      | Replacement sprites for Lara's underwater bubbles (OG sprites are cut off).                                                                                                                                                                                                                                                                       |
| `pickup_aid`                      | TR1, TR2 | Sprite sequence for pickup aids option; custom levels should define a suitable sprite sequence in slot 185.                                                                                                                                                                                                                                       |
| `photo`                           | TR1, TR2 | Camera shutter SFX for photo mode (needed only for cutscene levels).                                                                                                                                                                                                                                                                              |
| `crystal`                         | TR1, TR2 | Replacement savegame crystal model (PS1 style).                                                                                                                                                                                                                                                                                                   |
| `scion_collision`                 | TR1      | Increases collision radius on the targetable Scion so it can be shot with the shotgun.                                                                                                                                                                                                                                                            |
| `guardian_death_commands`         | TR2      | Bird guardian death anim command to end the level on the final frame (TRX removes the hard-coded behavior).                                                                                                                                                                                                                                       |
| `mines_pushblocks`                | TR1      | Restores missing scraping SFX for pushblock types 2/3/4 by injecting anim command data.                                                                                                                                                                                                                                                           |
| `boat_bits`                       | TR2      | Model for `boat_bits` (221) used to show the boat exploding when it crosses mines.                                                                                                                                                                                                                                                              |
| `explosion`                       | TR1      | Explosion sprites for certain console commands.                                                                                                                                                                                                                                                                                                   |
| `misc_sprites`                    | TR1, TR2 | Various special-effect sprites such as snowflakes, shadow sprites, and the pink blood sequence used by `blood_2`.                                                                                                                                                                                                                              |
| `item_sprites`                    | TR1      | Provides pickup sprites for the pistol ammunition and the Scion when 3D pickups are disabled. |

### Level-specific mods

| Mod           | Usage    | Purpose                                                                                     |
| ---                      | ---      | ---                                                                                         |
| `*_cameras`          | TR1, TR2 | Positional adjustments for cameras that can otherwise cause visual issues.                  |
| `*_fd`               | TR1, TR2 | Fixes for floor data issues in original levels.                                             |
| `*_itemrots`         | TR1, TR2 | Pickup item rotations for better visuals with 3D pickups.                                   |
| `*_meshfixes`        | TR1      | Miscellaneous mesh adjustments for objects (e.g., to avoid z-fighting).                     |
| `*_music_tracks`     | TR2      | Trigger adjustments to convert music track numbers to match file names (OG levels only).    |
| `*_pickup_meshes`    | TR1, TR2 | Pickup mesh edits (e.g., rescaling keys / specific pickups).                                |
| `*_sfx`              | TR1, TR2 | Various SFX fixes/additions.                                                                |
| `*_skybox`           | TR1      | Predefined skybox injected into specific levels, and specific rooms marked to use it.       |
| `*_textures`         | TR1, TR2 | Texture fixes in original levels (e.g., gaps, wrong colors).                                |
| `cistern_plants`     | TR1      | Disables animation on sprite ID 193 in The Cistern and Tomb of Tihocan.                     |
| `detonator_lights`   | TR2      | Adds animation commands to the Bartoli's Hideout detonator to control the dynamic lighting. |
| `khamoon_mummy`      | TR1      | Mummy in City of Khamoon room 25 (present on PS1, missing on PC).                           |
| `seaweed_collision`  | TR2      | Fixes seaweed in Living Quarters blocking Lara from exiting the water.                      |
| `breakable_tile_sfx` | TR2      | Adds missing breakable tiles (collapsing floor) sounds that are otherwise silent in the OG. |
| `loose_boards_sfx`   | TR2      | Adds missing breakable tiles (collapsing floor) sounds that are otherwise silent in the OG. |
| `dagger_sprite`      | TR2      | Adds a UI sprite for the Dagger of Xian when 3D pickups are disabled.                       |
| `*_item_sprites`     | TR2      | Provides weapon sprites for Floating Islands and The Dragon's Lair when 3D pickups are disabled. |
| `lara_feet_sfx`      | TR1      | Resets Lara's footstep sound effects in the gym level to allow for contextual outfit SFX.   |
