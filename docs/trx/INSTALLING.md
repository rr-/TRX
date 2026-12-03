# Windows (installer)

## Installing (simplified)

1. Download the latest combined TRX installer.
2. Choose a destination directory for TRX itself.
3. Select whichever game packs you want to add:
   - `TR1`, `TR2`, and `TR3` from your original Steam, GOG, or disc installs.
   - `TR1:UB`, `TR1 PC Demo`, and `TR2:GM` as direct downloads from Lost Artefacts.
   - `TR3:LA` from your original disc install.
4. Let the installer remap the original files into the combined `games/<game-id>/` hierarchy.

> [!NOTE]
> When downloading TRX, you might see a warning from Windows Defender, your browser, or another security tool. Modern antivirus systems use AI-based heuristics - they flag anything uncommon or unsigned as suspicious, even if it's perfectly safe. TRX can trigger these alerts because:
>
> - It isn't signed with an expensive commercial certificate.
> - It’s a small, community-made project, not a big corporate release, meaning tools err on the side of caution.
> - It comes straight from us, not the Microsoft Store.
>
> TRX is open-source, so if you're curious, you can peek at everything on [GitHub](https://github.com/LostArtefacts/TRX/).

# Windows / Linux

## Installing (manual)

1. Download the combined TRX zip file.
2. Extract the zip file into a directory of your choice.
   Make sure you choose to overwrite existing directories and files.
3. Copy your original game files into the new combined hierarchy. Please refer
   to ["Manually copying original game files"](#manually-copying-original-game-files)
   section in this document.

## Split installs and custom paths

By default, TRX expects a bundled layout where the executable sits next to
the `cfg/` and `games/` directories. If you want to keep the executable in a
different location, such as `/usr/local/bin`, you can override the runtime
paths with environment variables:

- `TRX_DIR`  
  Defaults to the directory that contains the executable. The directories below
  default to locations inside it. Set this variable to move the installation
  tree, including `modules/` and `scripts/`.
- `TRX_CONFIG_DIR`  
  Defaults to `<trx_dir>/cfg`.
- `TRX_CACHE_DIR`  
  Defaults to `<trx_dir>/cache`.
- `TRX_GAMES_DIR`  
  Defaults to `<trx_dir>/games`.
- `TRX_SCREENSHOTS_DIR`  
  Defaults to `<trx_dir>/screenshots`.
- `TRX_SAVES_DIR`  
  Defaults to `<trx_dir>/saves`.

For example, a wrapper script can keep the binary in one location while
pointing TRX at a separate game-data directory:

```sh
#!/bin/sh
export TRX_DIR="/usr/local/share/TRX"
export TRX_GAMES_DIR="$HOME/Work/TRX/games"
export TRX_CONFIG_DIR="$HOME/Work/TRX/cfg"
export TRX_SAVES_DIR="$HOME/Work/TRX/saves"
export TRX_SCREENSHOTS_DIR="$HOME/Work/TRX/screenshots"
exec /usr/local/bin/TRX.bin "$@"
```

This is especially useful for package managers and ports that install the
binary outside the main TRX data tree.

## Verifying the installation

If you install everything correctly, your game directory should look more or less like this (click to expand):

<details data-id="file-tree-win">
<pre><code>.
├── cfg
│   ├── presets
│   │   ├── tr1-moveset.json5
│   │   ├── tr1-pc.json5
│   │   ├── tr1-ps1.json5
│   │   ├── tr2-moveset.json5
│   │   ├── tr2-pc.json5
│   │   ├── tr2-ps1.json5
│   │   ├── tr3-moveset.json5
│   │   ├── tr3-pc.json5
│   │   └── tr3-ps1.json5
│   ├── shaders
│   │   ├── 2d.glsl
│   │   ├── billboard.glsl
│   │   ├── common.glsl
│   │   ├── fbo.glsl
│   │   ├── fx_blit.glsl
│   │   ├── lights.glsl
│   │   ├── lights_common.glsl
│   │   ├── lights_tr3.glsl
│   │   ├── lights_tr4.glsl
│   │   ├── lights_tr12.glsl
│   │   ├── meshes.glsl
│   │   ├── meshes_tr3.glsl
│   │   ├── meshes_tr4.glsl
│   │   ├── meshes_tr12.glsl
│   │   ├── ui.glsl
│   │   └── vertex_id.glsl
│   ├── base_strings-de.json5
│   ├── base_strings-en-gb.json5
│   ├── base_strings-es.json5
│   ├── base_strings-fr.json5
│   ├── base_strings-gd.json5
│   ├── base_strings-it.json5
│   ├── base_strings-pl.json5
│   ├── base_strings-ru.json5
│   ├── base_strings-uk.json5
│   ├── base_strings.json5
│   ├── object_combos.json5
│   ├── object_families.json5
│   ├── object_links.json5
│   ├── outfits.json5
│   ├── poses.json5
│   ├── shell.json5*
│   ├── TR1X.json5*
│   ├── TR2X.json5*
│   ├── TR3X.json5*
│   └── ui.json5
├── games
│   ├── tr1
│   │   ├── fmv
│   │   │   ├── cafe.rpl
│   │   │   ├── canyon.rpl
│   │   │   ├── core.avi
│   │   │   ├── end.rpl
│   │   │   ├── escape.rpl
│   │   │   ├── lift.rpl
│   │   │   ├── mansion.rpl
│   │   │   ├── prison.rpl
│   │   │   ├── pyramid.rpl
│   │   │   ├── snow.rpl
│   │   │   └── vision.rpl
│   │   ├── images
│   │   │   ├── og
│   │   │   │   ├── pc
│   │   │   │   │   ├── credits_1.webp
│   │   │   │   │   ├── credits_2.webp
│   │   │   │   │   ├── credits_3.webp
│   │   │   │   │   ├── eidos.webp
│   │   │   │   │   ├── end.webp
│   │   │   │   │   ├── install.webp
│   │   │   │   │   └── title.webp
│   │   │   │   └── ps1
│   │   │   │       ├── atlantis.webp
│   │   │   │       ├── credits_ps1.webp
│   │   │   │       ├── egypt.webp
│   │   │   │       ├── eidos.webp
│   │   │   │       ├── end.webp
│   │   │   │       ├── greece.webp
│   │   │   │       ├── gym.webp
│   │   │   │       ├── peru.webp
│   │   │   │       └── title.webp
│   │   │   ├── atlantis.webp
│   │   │   ├── credits_1.webp
│   │   │   ├── credits_2.webp
│   │   │   ├── credits_3.webp
│   │   │   ├── credits_3_alt.webp
│   │   │   ├── credits_ps1.webp
│   │   │   ├── egypt.webp
│   │   │   ├── eidos.webp
│   │   │   ├── end.webp
│   │   │   ├── greece.webp
│   │   │   ├── greece_saturn.webp
│   │   │   ├── gym.webp
│   │   │   ├── install.webp
│   │   │   ├── peru.webp
│   │   │   ├── title.webp
│   │   │   └── title_og_alt.webp
│   │   ├── injections
│   │   │   ├── atlantis_door_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   └── 0001.wav
│   │   │   │   └── mod.txt
│   │   │   ├── atlantis_textures
│   │   │   │   ├── textures
│   │   │   │   │   ├── overwrite_0000.png
│   │   │   │   │   └── overwrite_0001.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── room_edit_meta.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── binoculars
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   └── mod.txt
│   │   │   ├── bubbles
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cameras
│   │   │   │   ├── cat.txt
│   │   │   │   ├── egypt.txt
│   │   │   │   ├── mines.txt
│   │   │   │   └── mod.txt
│   │   │   ├── cat_textures
│   │   │   │   ├── textures
│   │   │   │   │   ├── overwrite_0000.png
│   │   │   │   │   ├── overwrite_0001.png
│   │   │   │   │   ├── overwrite_0002.png
│   │   │   │   │   ├── overwrite_0003.png
│   │   │   │   │   └── overwrite_0004.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── room_edits.txt
│   │   │   │   └── texture_edits.txt
│   │   │   ├── cistern_plants
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cistern_skybox
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── colosseum_skybox
│   │   │   │   ├── content.wad2
│   │   │   │   ├── floor_edits.txt
│   │   │   │   └── mod.txt
│   │   │   ├── controls_models
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── crystal
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── crystals
│   │   │   │   ├── cat.txt
│   │   │   │   ├── egypt.txt
│   │   │   │   ├── hive.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── stronghold.txt
│   │   │   ├── cut1_setup
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   ├── 0005.wav
│   │   │   │   │   ├── 0006.wav
│   │   │   │   │   ├── 0007.wav
│   │   │   │   │   ├── 0008.wav
│   │   │   │   │   ├── 0009.wav
│   │   │   │   │   ├── 0010.wav
│   │   │   │   │   ├── 0011.wav
│   │   │   │   │   ├── 0012.wav
│   │   │   │   │   ├── 0013.wav
│   │   │   │   │   ├── 0014.wav
│   │   │   │   │   ├── 0015.wav
│   │   │   │   │   ├── 0016.wav
│   │   │   │   │   ├── 0017.wav
│   │   │   │   │   ├── 0018.wav
│   │   │   │   │   ├── 0019.wav
│   │   │   │   │   ├── 0020.wav
│   │   │   │   │   ├── 0021.wav
│   │   │   │   │   ├── 0022.wav
│   │   │   │   │   ├── 0023.wav
│   │   │   │   │   ├── 0024.wav
│   │   │   │   │   ├── 0025.wav
│   │   │   │   │   ├── 0026.wav
│   │   │   │   │   ├── 0027.wav
│   │   │   │   │   ├── 0028.wav
│   │   │   │   │   ├── 0029.wav
│   │   │   │   │   ├── 0030.wav
│   │   │   │   │   ├── 0031.wav
│   │   │   │   │   ├── 0032.wav
│   │   │   │   │   ├── 0033.wav
│   │   │   │   │   ├── 0034.wav
│   │   │   │   │   ├── 0035.wav
│   │   │   │   │   ├── 0036.wav
│   │   │   │   │   ├── 0037.wav
│   │   │   │   │   ├── 0038.wav
│   │   │   │   │   ├── 0039.wav
│   │   │   │   │   └── 0040.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut2_setup
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   ├── 0005.wav
│   │   │   │   │   ├── 0006.wav
│   │   │   │   │   ├── 0007.wav
│   │   │   │   │   ├── 0008.wav
│   │   │   │   │   ├── 0009.wav
│   │   │   │   │   ├── 0010.wav
│   │   │   │   │   ├── 0011.wav
│   │   │   │   │   ├── 0012.wav
│   │   │   │   │   ├── 0013.wav
│   │   │   │   │   ├── 0014.wav
│   │   │   │   │   ├── 0015.wav
│   │   │   │   │   ├── 0016.wav
│   │   │   │   │   ├── 0017.wav
│   │   │   │   │   ├── 0018.wav
│   │   │   │   │   ├── 0019.wav
│   │   │   │   │   ├── 0020.wav
│   │   │   │   │   ├── 0021.wav
│   │   │   │   │   ├── 0022.wav
│   │   │   │   │   ├── 0023.wav
│   │   │   │   │   ├── 0024.wav
│   │   │   │   │   ├── 0025.wav
│   │   │   │   │   ├── 0026.wav
│   │   │   │   │   ├── 0027.wav
│   │   │   │   │   ├── 0028.wav
│   │   │   │   │   ├── 0029.wav
│   │   │   │   │   ├── 0030.wav
│   │   │   │   │   ├── 0031.wav
│   │   │   │   │   ├── 0032.wav
│   │   │   │   │   ├── 0033.wav
│   │   │   │   │   ├── 0034.wav
│   │   │   │   │   ├── 0035.wav
│   │   │   │   │   ├── 0036.wav
│   │   │   │   │   ├── 0037.wav
│   │   │   │   │   ├── 0038.wav
│   │   │   │   │   ├── 0039.wav
│   │   │   │   │   └── 0040.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut3_setup
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   ├── 0005.wav
│   │   │   │   │   ├── 0006.wav
│   │   │   │   │   ├── 0007.wav
│   │   │   │   │   ├── 0008.wav
│   │   │   │   │   ├── 0009.wav
│   │   │   │   │   ├── 0010.wav
│   │   │   │   │   ├── 0011.wav
│   │   │   │   │   ├── 0012.wav
│   │   │   │   │   ├── 0013.wav
│   │   │   │   │   ├── 0014.wav
│   │   │   │   │   ├── 0015.wav
│   │   │   │   │   ├── 0016.wav
│   │   │   │   │   ├── 0017.wav
│   │   │   │   │   ├── 0018.wav
│   │   │   │   │   ├── 0019.wav
│   │   │   │   │   ├── 0020.wav
│   │   │   │   │   ├── 0021.wav
│   │   │   │   │   ├── 0022.wav
│   │   │   │   │   ├── 0023.wav
│   │   │   │   │   ├── 0024.wav
│   │   │   │   │   ├── 0025.wav
│   │   │   │   │   ├── 0026.wav
│   │   │   │   │   ├── 0027.wav
│   │   │   │   │   ├── 0028.wav
│   │   │   │   │   ├── 0029.wav
│   │   │   │   │   ├── 0030.wav
│   │   │   │   │   ├── 0031.wav
│   │   │   │   │   ├── 0032.wav
│   │   │   │   │   ├── 0033.wav
│   │   │   │   │   ├── 0034.wav
│   │   │   │   │   ├── 0035.wav
│   │   │   │   │   ├── 0036.wav
│   │   │   │   │   ├── 0037.wav
│   │   │   │   │   ├── 0038.wav
│   │   │   │   │   ├── 0039.wav
│   │   │   │   │   └── 0040.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut3_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── room_edit_meta.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── cut4_setup
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   ├── 0005.wav
│   │   │   │   │   ├── 0006.wav
│   │   │   │   │   ├── 0007.wav
│   │   │   │   │   ├── 0008.wav
│   │   │   │   │   ├── 0009.wav
│   │   │   │   │   ├── 0010.wav
│   │   │   │   │   ├── 0011.wav
│   │   │   │   │   ├── 0012.wav
│   │   │   │   │   ├── 0013.wav
│   │   │   │   │   ├── 0014.wav
│   │   │   │   │   ├── 0015.wav
│   │   │   │   │   ├── 0016.wav
│   │   │   │   │   ├── 0017.wav
│   │   │   │   │   ├── 0018.wav
│   │   │   │   │   ├── 0019.wav
│   │   │   │   │   ├── 0020.wav
│   │   │   │   │   ├── 0021.wav
│   │   │   │   │   ├── 0022.wav
│   │   │   │   │   ├── 0023.wav
│   │   │   │   │   ├── 0024.wav
│   │   │   │   │   ├── 0025.wav
│   │   │   │   │   ├── 0026.wav
│   │   │   │   │   ├── 0027.wav
│   │   │   │   │   ├── 0028.wav
│   │   │   │   │   ├── 0029.wav
│   │   │   │   │   ├── 0030.wav
│   │   │   │   │   ├── 0031.wav
│   │   │   │   │   ├── 0032.wav
│   │   │   │   │   ├── 0033.wav
│   │   │   │   │   ├── 0034.wav
│   │   │   │   │   ├── 0035.wav
│   │   │   │   │   ├── 0036.wav
│   │   │   │   │   ├── 0037.wav
│   │   │   │   │   ├── 0038.wav
│   │   │   │   │   ├── 0039.wav
│   │   │   │   │   └── 0040.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut4_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── floor_edits.txt
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── door58_frames
│   │   │   │   └── mod.txt
│   │   │   ├── door59_frames
│   │   │   │   └── mod.txt
│   │   │   ├── door59_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── door60_frames
│   │   │   │   └── mod.txt
│   │   │   ├── door61_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── egypt_textures
│   │   │   │   ├── textures
│   │   │   │   │   ├── overwrite_0000.png
│   │   │   │   │   ├── overwrite_0001.png
│   │   │   │   │   ├── overwrite_0002.png
│   │   │   │   │   └── overwrite_0003.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── room_edits.txt
│   │   │   │   └── texture_edits.txt
│   │   │   ├── explosion
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── floor_data_fixes
│   │   │   │   ├── atlantis.txt
│   │   │   │   ├── cat.txt
│   │   │   │   ├── caves.txt
│   │   │   │   ├── cistern.txt
│   │   │   │   ├── colosseum.txt
│   │   │   │   ├── egypt.txt
│   │   │   │   ├── folly.txt
│   │   │   │   ├── hive.txt
│   │   │   │   ├── khamoon.txt
│   │   │   │   ├── mines.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── obelisk.txt
│   │   │   │   ├── pyramid.txt
│   │   │   │   ├── qualopec.txt
│   │   │   │   ├── sanctuary.txt
│   │   │   │   ├── stronghold.txt
│   │   │   │   ├── tihocan.txt
│   │   │   │   └── valley.txt
│   │   │   ├── folly_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── font
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── gun_glow
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── inv_background
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── item_rotation_fixes
│   │   │   │   ├── atlantis.txt
│   │   │   │   ├── cat.txt
│   │   │   │   ├── caves.txt
│   │   │   │   ├── cistern.txt
│   │   │   │   ├── colosseum.txt
│   │   │   │   ├── egypt.txt
│   │   │   │   ├── folly.txt
│   │   │   │   ├── hive.txt
│   │   │   │   ├── khamoon.txt
│   │   │   │   ├── midas.txt
│   │   │   │   ├── mines.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── obelisk.txt
│   │   │   │   ├── pyramid.txt
│   │   │   │   ├── qualopec.txt
│   │   │   │   ├── sanctuary.txt
│   │   │   │   ├── stronghold.txt
│   │   │   │   ├── tihocan.txt
│   │   │   │   ├── valley.txt
│   │   │   │   └── vilcabamba.txt
│   │   │   ├── item_sprites
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── khamoon_mummy
│   │   │   │   └── mod.txt
│   │   │   ├── khamoon_textures
│   │   │   │   ├── textures
│   │   │   │   │   ├── overwrite_0000.png
│   │   │   │   │   ├── overwrite_0001.png
│   │   │   │   │   ├── overwrite_0002.png
│   │   │   │   │   └── overwrite_0003.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── room_edits.txt
│   │   │   │   └── texture_edits.txt
│   │   │   ├── lara_animations
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   ├── 0005.wav
│   │   │   │   │   ├── 0006.wav
│   │   │   │   │   └── 0007.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_extra
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_feet_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   └── 0004.wav
│   │   │   │   └── mod.txt
│   │   │   ├── lara_guns
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   ├── 0005.wav
│   │   │   │   │   ├── 0006.wav
│   │   │   │   │   ├── 0007.wav
│   │   │   │   │   ├── 0008.wav
│   │   │   │   │   ├── 0009.wav
│   │   │   │   │   ├── 0010.wav
│   │   │   │   │   ├── 0011.wav
│   │   │   │   │   ├── 0012.wav
│   │   │   │   │   ├── 0013.wav
│   │   │   │   │   ├── 0014.wav
│   │   │   │   │   ├── 0015.wav
│   │   │   │   │   └── 0016.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_gym_guns
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   ├── 0005.wav
│   │   │   │   │   ├── 0006.wav
│   │   │   │   │   ├── 0007.wav
│   │   │   │   │   ├── 0008.wav
│   │   │   │   │   ├── 0009.wav
│   │   │   │   │   ├── 0010.wav
│   │   │   │   │   ├── 0011.wav
│   │   │   │   │   ├── 0012.wav
│   │   │   │   │   ├── 0013.wav
│   │   │   │   │   ├── 0014.wav
│   │   │   │   │   ├── 0015.wav
│   │   │   │   │   ├── 0016.wav
│   │   │   │   │   ├── 0017.wav
│   │   │   │   │   ├── 0018.wav
│   │   │   │   │   ├── 0019.wav
│   │   │   │   │   └── 0020.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_outfits
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   └── 0004.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── meshfixes
│   │   │   │   ├── cat.txt
│   │   │   │   ├── egypt.txt
│   │   │   │   ├── khamoon.txt
│   │   │   │   ├── mines.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── obelisk.txt
│   │   │   │   └── sanctuary.txt
│   │   │   ├── mines_door_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   └── 0001.wav
│   │   │   │   └── mod.txt
│   │   │   ├── mines_pushblocks
│   │   │   │   └── mod.txt
│   │   │   ├── misc_sprites
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── obelisk_skybox
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── panther_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── pda_model
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── photo
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   └── mod.txt
│   │   │   ├── pickup_aid
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── ps1_blend
│   │   │   │   ├── atlantis.txt
│   │   │   │   ├── cistern.txt
│   │   │   │   ├── colosseum.txt
│   │   │   │   ├── cut1.txt
│   │   │   │   ├── cut3.txt
│   │   │   │   ├── cut4.txt
│   │   │   │   ├── folly.txt
│   │   │   │   ├── gym.txt
│   │   │   │   ├── khamoon.txt
│   │   │   │   ├── midas.txt
│   │   │   │   ├── mines.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── obelisk.txt
│   │   │   │   ├── pyramid.txt
│   │   │   │   ├── qualopec.txt
│   │   │   │   ├── sanctuary.txt
│   │   │   │   ├── tihocan.txt
│   │   │   │   ├── valley.txt
│   │   │   │   └── vilcabamba.txt
│   │   │   ├── qualopec_door_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── qualopec_textures
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   └── 0001.wav
│   │   │   │   ├── textures
│   │   │   │   │   ├── overwrite_0000.png
│   │   │   │   │   └── overwrite_0001.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── sanctuary_scion
│   │   │   │   └── mod.txt
│   │   │   ├── scion_alignment
│   │   │   │   └── mod.txt
│   │   │   ├── scion_collision
│   │   │   │   ├── frame_replace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── shimmy_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   └── 0001.wav
│   │   │   │   └── mod.txt
│   │   │   ├── skate_kid_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── sparks_gfx
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── sprite_alignment
│   │   │   │   └── mod.txt
│   │   │   ├── texture_fixes
│   │   │   │   ├── caves
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       ├── overwrite_0001.png
│   │   │   │   │       └── overwrite_0002.png
│   │   │   │   ├── cistern
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       └── overwrite_0001.png
│   │   │   │   ├── colosseum
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       └── overwrite_0001.png
│   │   │   │   ├── folly
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       └── overwrite_0001.png
│   │   │   │   ├── gym
│   │   │   │   │   └── textures
│   │   │   │   │       └── overwrite_0000.png
│   │   │   │   ├── hive
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       └── overwrite_0001.png
│   │   │   │   ├── midas
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       ├── overwrite_0001.png
│   │   │   │   │       ├── overwrite_0002.png
│   │   │   │   │       ├── overwrite_0003.png
│   │   │   │   │       ├── overwrite_0004.png
│   │   │   │   │       ├── overwrite_0005.png
│   │   │   │   │       ├── overwrite_0006.png
│   │   │   │   │       └── overwrite_0007.png
│   │   │   │   ├── mines
│   │   │   │   │   ├── textures
│   │   │   │   │   │   ├── overwrite_0000.png
│   │   │   │   │   │   └── overwrite_0001.png
│   │   │   │   │   └── palette.bin
│   │   │   │   ├── obelisk
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       ├── overwrite_0001.png
│   │   │   │   │       ├── overwrite_0002.png
│   │   │   │   │       ├── overwrite_0003.png
│   │   │   │   │       └── overwrite_0004.png
│   │   │   │   ├── pyramid
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       └── overwrite_0001.png
│   │   │   │   ├── sanctuary
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       └── overwrite_0001.png
│   │   │   │   ├── stronghold
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       └── overwrite_0001.png
│   │   │   │   ├── tihocan
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       └── overwrite_0001.png
│   │   │   │   ├── title
│   │   │   │   │   └── textures
│   │   │   │   │       └── overwrite_0000.png
│   │   │   │   ├── valley
│   │   │   │   │   └── textures
│   │   │   │   │       ├── overwrite_0000.png
│   │   │   │   │       └── overwrite_0001.png
│   │   │   │   ├── caves.txt
│   │   │   │   ├── cistern.txt
│   │   │   │   ├── colosseum.txt
│   │   │   │   ├── cut1.txt
│   │   │   │   ├── folly.txt
│   │   │   │   ├── gym.txt
│   │   │   │   ├── hive.txt
│   │   │   │   ├── midas.txt
│   │   │   │   ├── mines.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── obelisk.txt
│   │   │   │   ├── pyramid.txt
│   │   │   │   ├── sanctuary.txt
│   │   │   │   ├── stronghold.txt
│   │   │   │   ├── tihocan.txt
│   │   │   │   ├── title.txt
│   │   │   │   └── valley.txt
│   │   │   ├── tihocan_skybox
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── uw_switch_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── uzi_sfx
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   └── mod.txt
│   │   │   ├── valley_skybox
│   │   │   │   ├── content.wad2
│   │   │   │   ├── floor_edits.txt
│   │   │   │   └── mod.txt
│   │   │   ├── vilcabamba_door_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── vilcabamba_textures
│   │   │   │   ├── textures
│   │   │   │   │   ├── overwrite_0000.png
│   │   │   │   │   ├── overwrite_0001.png
│   │   │   │   │   └── overwrite_0002.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── room_edit_meta.txt
│   │   │   │   ├── room_edits.txt
│   │   │   │   └── texture_edits.txt
│   │   │   ├── wall_switch_sfx
│   │   │   │   └── mod.txt
│   │   │   └── winston_model
│   │   │       ├── samples
│   │   │       │   ├── 0000.wav
│   │   │       │   ├── 0001.wav
│   │   │       │   ├── 0002.wav
│   │   │       │   ├── 0003.wav
│   │   │       │   ├── 0004.wav
│   │   │       │   ├── 0005.wav
│   │   │       │   ├── 0006.wav
│   │   │       │   ├── 0007.wav
│   │   │       │   ├── 0008.wav
│   │   │       │   ├── 0009.wav
│   │   │       │   ├── 0010.wav
│   │   │       │   ├── 0011.wav
│   │   │       │   ├── 0012.wav
│   │   │       │   ├── 0013.wav
│   │   │       │   └── 0014.wav
│   │   │       ├── content.wad2
│   │   │       └── mod.txt
│   │   ├── levels
│   │   │   ├── cut1.phd
│   │   │   ├── cut2.phd
│   │   │   ├── cut3.phd
│   │   │   ├── cut4.phd
│   │   │   ├── gym.phd
│   │   │   ├── level1.phd
│   │   │   ├── level2.phd
│   │   │   ├── level3a.phd
│   │   │   ├── level3b.phd
│   │   │   ├── level4.phd
│   │   │   ├── level5.phd
│   │   │   ├── level6.phd
│   │   │   ├── level7a.phd
│   │   │   ├── level7b.phd
│   │   │   ├── level8a.phd
│   │   │   ├── level8b.phd
│   │   │   ├── level8c.phd
│   │   │   ├── level10a.phd
│   │   │   ├── level10b.phd
│   │   │   ├── level10c.phd
│   │   │   └── title.phd
│   │   ├── music
│   │   │   ├── track02.flac
│   │   │   ├── track03.flac
│   │   │   ├── track04.flac
│   │   │   ├── track05.flac
│   │   │   ├── track06.flac
│   │   │   ├── track07.flac
│   │   │   ├── track08.flac
│   │   │   ├── track09.flac
│   │   │   ├── track10.flac
│   │   │   ├── track11.flac
│   │   │   ├── track12.flac
│   │   │   ├── track13.flac
│   │   │   ├── track14.flac
│   │   │   ├── track15.flac
│   │   │   ├── track16.flac
│   │   │   ├── track17.flac
│   │   │   ├── track18.flac
│   │   │   ├── track19.flac
│   │   │   ├── track20.flac
│   │   │   ├── track21.flac
│   │   │   ├── track22.flac
│   │   │   ├── track23.flac
│   │   │   ├── track24.flac
│   │   │   ├── track25.flac
│   │   │   ├── track26.flac
│   │   │   ├── track27.flac
│   │   │   ├── track28.flac
│   │   │   ├── track29.flac
│   │   │   ├── track30.flac
│   │   │   ├── track31.flac
│   │   │   ├── track32.flac
│   │   │   ├── track33.flac
│   │   │   ├── track34.flac
│   │   │   ├── track35.flac
│   │   │   ├── track36.flac
│   │   │   ├── track37.flac
│   │   │   ├── track38.flac
│   │   │   ├── track39.flac
│   │   │   ├── track40.flac
│   │   │   ├── track41.flac
│   │   │   ├── track42.flac
│   │   │   ├── track43.flac
│   │   │   ├── track44.flac
│   │   │   ├── track45.flac
│   │   │   ├── track46.flac
│   │   │   ├── track47.flac
│   │   │   ├── track48.flac
│   │   │   ├── track49.flac
│   │   │   ├── track50.flac
│   │   │   ├── track51.flac
│   │   │   ├── track52.flac
│   │   │   ├── track53.flac
│   │   │   ├── track54.flac
│   │   │   ├── track55.flac
│   │   │   ├── track56.flac
│   │   │   ├── track57.flac
│   │   │   ├── track58.flac
│   │   │   ├── track59.flac
│   │   │   └── track60.flac
│   │   ├── scripts
│   │   │   ├── _game.lua
│   │   │   ├── gym.lua
│   │   │   ├── level3b.lua
│   │   │   ├── level8c.lua
│   │   │   └── level10b.lua
│   │   ├── catalog_item_actions.csv
│   │   ├── catalog_lara_anims.csv
│   │   ├── catalog_lara_states.csv
│   │   ├── catalog_music.csv
│   │   ├── catalog_objects.csv
│   │   ├── catalog_samples.csv
│   │   ├── gameflow.json5
│   │   ├── inv_ring.json5
│   │   ├── strings-de.json5
│   │   ├── strings-en-gb.json5
│   │   ├── strings-es.json5
│   │   ├── strings-fr.json5
│   │   ├── strings-gd.json5
│   │   ├── strings-it.json5
│   │   ├── strings-pl.json5
│   │   ├── strings-ru.json5
│   │   ├── strings-uk.json5
│   │   ├── strings.json5
│   │   └── weapons.json5
│   ├── tr1-demo-pc
│   │   ├── gameflow.json5
│   │   ├── strings-de.json5
│   │   ├── strings-es.json5
│   │   ├── strings-fr.json5
│   │   ├── strings-gd.json5
│   │   ├── strings-it.json5
│   │   ├── strings-pl.json5
│   │   ├── strings-ru.json5
│   │   ├── strings-uk.json5
│   │   └── strings.json5
│   ├── tr1-level
│   │   ├── gameflow.json5
│   │   ├── strings-de.json5
│   │   ├── strings-es.json5
│   │   ├── strings-fr.json5
│   │   ├── strings-gd.json5
│   │   ├── strings-it.json5
│   │   ├── strings-pl.json5
│   │   ├── strings-ru.json5
│   │   ├── strings-uk.json5
│   │   └── strings.json5
│   ├── tr1-ub
│   │   ├── images
│   │   │   ├── og
│   │   │   │   └── pc
│   │   │   │       ├── credits_ub.webp
│   │   │   │       └── title_ub.webp
│   │   │   ├── credits_ub.webp
│   │   │   ├── title_ub.webp
│   │   │   ├── ub_loading1.webp
│   │   │   └── ub_loading2.webp
│   │   ├── levels
│   │   │   ├── cat.phd
│   │   │   ├── egypt.phd
│   │   │   ├── end2.phd
│   │   │   └── end.phd
│   │   ├── scripts
│   │   │   └── _game.lua
│   │   ├── gameflow.json5
│   │   ├── strings-de.json5
│   │   ├── strings-es.json5
│   │   ├── strings-fr.json5
│   │   ├── strings-gd.json5
│   │   ├── strings-it.json5
│   │   ├── strings-pl.json5
│   │   ├── strings-ru.json5
│   │   ├── strings-uk.json5
│   │   └── strings.json5
│   ├── tr2
│   │   ├── fmv
│   │   │   ├── ancient.rpl
│   │   │   ├── crash.rpl
│   │   │   ├── end.rpl
│   │   │   ├── jeep.rpl
│   │   │   ├── landing.rpl
│   │   │   ├── logo.rpl
│   │   │   ├── modern.rpl
│   │   │   └── ms.rpl
│   │   ├── images
│   │   │   ├── 3x2
│   │   │   │   ├── china.webp
│   │   │   │   ├── credit01.webp
│   │   │   │   ├── credit02.webp
│   │   │   │   ├── credit03.webp
│   │   │   │   ├── credit04.webp
│   │   │   │   ├── credit05.webp
│   │   │   │   ├── credit06.webp
│   │   │   │   ├── credit07.webp
│   │   │   │   ├── credit08.webp
│   │   │   │   ├── end.webp
│   │   │   │   ├── legal_eu.webp
│   │   │   │   ├── legal_us.webp
│   │   │   │   ├── mansion.webp
│   │   │   │   ├── rig.webp
│   │   │   │   ├── tibet.webp
│   │   │   │   ├── titan.webp
│   │   │   │   ├── title_eu.webp
│   │   │   │   ├── title_us.webp
│   │   │   │   └── venice.webp
│   │   │   ├── 4x3
│   │   │   │   ├── china.webp
│   │   │   │   ├── credit01.webp
│   │   │   │   ├── credit02.webp
│   │   │   │   ├── credit03.webp
│   │   │   │   ├── credit04.webp
│   │   │   │   ├── credit05.webp
│   │   │   │   ├── credit06.webp
│   │   │   │   ├── credit07.webp
│   │   │   │   ├── credit08.webp
│   │   │   │   ├── end.webp
│   │   │   │   ├── legal_eu.webp
│   │   │   │   ├── legal_us.webp
│   │   │   │   ├── mansion.webp
│   │   │   │   ├── rig.webp
│   │   │   │   ├── tibet.webp
│   │   │   │   ├── titan.webp
│   │   │   │   ├── title_eu.webp
│   │   │   │   ├── title_us.webp
│   │   │   │   └── venice.webp
│   │   │   ├── og
│   │   │   │   └── pc
│   │   │   │       ├── china.webp
│   │   │   │       ├── credit01.webp
│   │   │   │       ├── credit02.webp
│   │   │   │       ├── credit03.webp
│   │   │   │       ├── credit04.webp
│   │   │   │       ├── credit05.webp
│   │   │   │       ├── credit06.webp
│   │   │   │       ├── credit07.webp
│   │   │   │       ├── credit08.webp
│   │   │   │       ├── end.webp
│   │   │   │       ├── legal.webp
│   │   │   │       ├── mansion.webp
│   │   │   │       ├── rig.webp
│   │   │   │       ├── tibet.webp
│   │   │   │       ├── titan.webp
│   │   │   │       ├── title_eu.webp
│   │   │   │       ├── title_us.webp
│   │   │   │       └── venice.webp
│   │   │   ├── china.webp
│   │   │   ├── credit01.webp
│   │   │   ├── credit02.webp
│   │   │   ├── credit03.webp
│   │   │   ├── credit04.webp
│   │   │   ├── credit05.webp
│   │   │   ├── credit06.webp
│   │   │   ├── credit07.webp
│   │   │   ├── credit08.webp
│   │   │   ├── end.webp
│   │   │   ├── legal_eu.webp
│   │   │   ├── legal_us.webp
│   │   │   ├── mansion.webp
│   │   │   ├── rig.webp
│   │   │   ├── tibet.webp
│   │   │   ├── titan.webp
│   │   │   ├── title_eu.webp
│   │   │   ├── title_us.webp
│   │   │   └── venice.webp
│   │   ├── injections
│   │   │   ├── barkhang_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── barkhang_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── barkhang_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── bartoli_textures
│   │   │   │   ├── textures
│   │   │   │   │   └── overwrite_0000.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── binoculars
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   └── mod.txt
│   │   │   ├── boat_bits
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── boat_sfx
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   └── mod.txt
│   │   │   ├── breakable_tile_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   └── 0002.wav
│   │   │   │   └── mod.txt
│   │   │   ├── cameras
│   │   │   │   ├── barkhang.txt
│   │   │   │   ├── deck.txt
│   │   │   │   ├── diving.txt
│   │   │   │   ├── kingdom.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── wall.txt
│   │   │   │   └── wreck.txt
│   │   │   ├── coldwar_textures
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── common_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── common_pickup_meshes_gm
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── controls_models
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── crystal
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── crystals
│   │   │   │   ├── barkhang.txt
│   │   │   │   ├── bartoli.txt
│   │   │   │   ├── catacombs.txt
│   │   │   │   ├── coldwar.txt
│   │   │   │   ├── deck.txt
│   │   │   │   ├── diving.txt
│   │   │   │   ├── fathoms.txt
│   │   │   │   ├── floating.txt
│   │   │   │   ├── fools.txt
│   │   │   │   ├── furnace.txt
│   │   │   │   ├── kingdom.txt
│   │   │   │   ├── lair.txt
│   │   │   │   ├── living.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── opera.txt
│   │   │   │   ├── palace.txt
│   │   │   │   ├── rig.txt
│   │   │   │   ├── tibet.txt
│   │   │   │   ├── vegas.txt
│   │   │   │   ├── venice.txt
│   │   │   │   ├── wall.txt
│   │   │   │   ├── wreck.txt
│   │   │   │   └── xian.txt
│   │   │   ├── cut2_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut3_gunflash
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut3_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut3_textures
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   └── 0003.wav
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── cut4_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut4_textures
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── dagger_sprite
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── deck_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── deck_plants
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── detonator_lights
│   │   │   │   └── mod.txt
│   │   │   ├── diving_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── diving_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   └── 0002.wav
│   │   │   │   └── mod.txt
│   │   │   ├── diving_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── room_edit_meta.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── door106_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── door107_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── door108_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── door110_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── door111_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── explosion
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── fathoms_goon_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   ├── 0005.wav
│   │   │   │   │   ├── 0006.wav
│   │   │   │   │   ├── 0007.wav
│   │   │   │   │   ├── 0008.wav
│   │   │   │   │   ├── 0009.wav
│   │   │   │   │   ├── 0010.wav
│   │   │   │   │   ├── 0011.wav
│   │   │   │   │   └── 0012.wav
│   │   │   │   └── mod.txt
│   │   │   ├── fathoms_plants
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── floating_item_sprites
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── floating_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── floating_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── floor_edits.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── room_edit_meta.txt
│   │   │   │   ├── room_edits.txt
│   │   │   │   └── vis_portal_edits.txt
│   │   │   ├── floor_data_fixes
│   │   │   │   ├── barkhang.txt
│   │   │   │   ├── catacombs.txt
│   │   │   │   ├── coldwar.txt
│   │   │   │   ├── deck.txt
│   │   │   │   ├── floating.txt
│   │   │   │   ├── gym.txt
│   │   │   │   ├── living.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── opera.txt
│   │   │   │   ├── palace.txt
│   │   │   │   ├── tibet.txt
│   │   │   │   ├── vegas.txt
│   │   │   │   ├── venice.txt
│   │   │   │   ├── wreck.txt
│   │   │   │   └── xian.txt
│   │   │   ├── font
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── fools_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── furnace_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── guardian_death_commands
│   │   │   │   └── mod.txt
│   │   │   ├── gym_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   └── 0002.wav
│   │   │   │   └── mod.txt
│   │   │   ├── gym_textures
│   │   │   │   ├── textures
│   │   │   │   │   ├── overwrite_0000.png
│   │   │   │   │   └── overwrite_0001.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── house_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   └── 0004.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── house_shower_frames
│   │   │   │   ├── cinematic_frames.bin
│   │   │   │   └── mod.txt
│   │   │   ├── house_textures
│   │   │   │   ├── textures
│   │   │   │   │   ├── overwrite_0000.png
│   │   │   │   │   └── overwrite_0001.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── inv_background
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── item_rotation_fixes
│   │   │   │   ├── barkhang.txt
│   │   │   │   ├── catacombs.txt
│   │   │   │   ├── coldwar.txt
│   │   │   │   ├── deck.txt
│   │   │   │   ├── diving.txt
│   │   │   │   ├── fathoms.txt
│   │   │   │   ├── floating.txt
│   │   │   │   ├── fools.txt
│   │   │   │   ├── furnace.txt
│   │   │   │   ├── house.txt
│   │   │   │   ├── kingdom.txt
│   │   │   │   ├── living.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── opera.txt
│   │   │   │   ├── palace.txt
│   │   │   │   ├── rig.txt
│   │   │   │   ├── tibet.txt
│   │   │   │   ├── vegas.txt
│   │   │   │   ├── venice.txt
│   │   │   │   ├── wall.txt
│   │   │   │   ├── wreck.txt
│   │   │   │   └── xian.txt
│   │   │   ├── lair_bartolipos
│   │   │   │   └── mod.txt
│   │   │   ├── lair_item_sprites
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_animations
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   └── 0002.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_extra
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_guns
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   └── 0004.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_gym_guns
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   └── 0005.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_house_guns
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   └── 0004.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_outfits
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   └── 0004.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_rifle_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── lara_vegas_guns
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   └── 0004.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── living_deck_goon_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   └── 0002.wav
│   │   │   │   └── mod.txt
│   │   │   ├── living_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── living_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   └── 0001.wav
│   │   │   │   └── mod.txt
│   │   │   ├── loose_boards_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── misc_sprites
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── music_tracks
│   │   │   │   ├── barkhang.txt
│   │   │   │   ├── bartoli.txt
│   │   │   │   ├── catacombs.txt
│   │   │   │   ├── coldwar.txt
│   │   │   │   ├── deck.txt
│   │   │   │   ├── diving.txt
│   │   │   │   ├── fathoms.txt
│   │   │   │   ├── floating.txt
│   │   │   │   ├── fools.txt
│   │   │   │   ├── furnace.txt
│   │   │   │   ├── gym.txt
│   │   │   │   ├── house.txt
│   │   │   │   ├── kingdom.txt
│   │   │   │   ├── lair.txt
│   │   │   │   ├── living.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── opera.txt
│   │   │   │   ├── palace.txt
│   │   │   │   ├── rig.txt
│   │   │   │   ├── tibet.txt
│   │   │   │   ├── vegas.txt
│   │   │   │   ├── venice.txt
│   │   │   │   ├── wall.txt
│   │   │   │   ├── wreck.txt
│   │   │   │   └── xian.txt
│   │   │   ├── objects
│   │   │   │   ├── coldwar.txt
│   │   │   │   ├── furnace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── opera_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   └── 0001.wav
│   │   │   │   └── mod.txt
│   │   │   ├── opera_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── pda_model
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── photo
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   └── mod.txt
│   │   │   ├── pickup_aid
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── portcullis_sfx
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   └── 0001.wav
│   │   │   │   └── mod.txt
│   │   │   ├── ps1_blend
│   │   │   │   ├── barkhang.txt
│   │   │   │   ├── bartoli.txt
│   │   │   │   ├── catacombs.txt
│   │   │   │   ├── cut3.txt
│   │   │   │   ├── deck.txt
│   │   │   │   ├── diving.txt
│   │   │   │   ├── fathoms.txt
│   │   │   │   ├── floating.txt
│   │   │   │   ├── gym.txt
│   │   │   │   ├── house.txt
│   │   │   │   ├── lair.txt
│   │   │   │   ├── living.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── opera.txt
│   │   │   │   ├── palace.txt
│   │   │   │   ├── rig.txt
│   │   │   │   ├── tibet.txt
│   │   │   │   ├── title.txt
│   │   │   │   ├── venice.txt
│   │   │   │   ├── wall.txt
│   │   │   │   ├── wreck.txt
│   │   │   │   └── xian.txt
│   │   │   ├── rig_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── rig_textures
│   │   │   │   ├── textures
│   │   │   │   │   └── overwrite_0000.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── room_edit_meta.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── scuba_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── seaweed_collision
│   │   │   │   └── mod.txt
│   │   │   ├── secret_fd
│   │   │   │   ├── bartoli.txt
│   │   │   │   ├── deck.txt
│   │   │   │   ├── fathoms.txt
│   │   │   │   ├── living.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── palace.txt
│   │   │   │   └── wreck.txt
│   │   │   ├── secret_models_gm
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── secret_models_og
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── shark_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── sparks_gfx
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── texture_fixes
│   │   │   │   ├── furnace
│   │   │   │   │   └── textures
│   │   │   │   │       └── overwrite_0000.png
│   │   │   │   ├── wreck
│   │   │   │   │   └── textures
│   │   │   │   │       └── overwrite_0000.png
│   │   │   │   ├── catacombs.txt
│   │   │   │   ├── cut2.txt
│   │   │   │   ├── deck.txt
│   │   │   │   ├── fathoms.txt
│   │   │   │   ├── fools.txt
│   │   │   │   ├── furnace.txt
│   │   │   │   ├── kingdom.txt
│   │   │   │   ├── lair.txt
│   │   │   │   ├── living.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── palace.txt
│   │   │   │   ├── title.txt
│   │   │   │   ├── wall.txt
│   │   │   │   └── wreck.txt
│   │   │   ├── tibet_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── vegas_textures
│   │   │   │   ├── textures
│   │   │   │   │   ├── overwrite_0000.png
│   │   │   │   │   └── overwrite_0001.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   └── mod.txt
│   │   │   ├── venice_textures
│   │   │   │   ├── textures
│   │   │   │   │   └── overwrite_0000.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── wall_switch_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── winston_model
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   ├── 0005.wav
│   │   │   │   │   ├── 0006.wav
│   │   │   │   │   ├── 0007.wav
│   │   │   │   │   ├── 0008.wav
│   │   │   │   │   ├── 0009.wav
│   │   │   │   │   ├── 0010.wav
│   │   │   │   │   ├── 0011.wav
│   │   │   │   │   ├── 0012.wav
│   │   │   │   │   ├── 0013.wav
│   │   │   │   │   └── 0014.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── wreck_goon_sfx
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   └── mod.txt
│   │   │   ├── wreck_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── wreck_plants
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── xian_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── xian_sfx
│   │   │   │   └── mod.txt
│   │   │   └── xian_textures
│   │   │       ├── content.wad2
│   │   │       ├── frames.txt
│   │   │       ├── mesh_edits.txt
│   │   │       ├── mod.txt
│   │   │       ├── room_edit_meta.txt
│   │   │       └── room_edits.txt
│   │   ├── levels
│   │   │   ├── assault.tr2
│   │   │   ├── boat.tr2
│   │   │   ├── catacomb.tr2
│   │   │   ├── cut1.tr2
│   │   │   ├── cut2.tr2
│   │   │   ├── cut3.tr2
│   │   │   ├── cut4.tr2
│   │   │   ├── deck.tr2
│   │   │   ├── emprtomb.tr2
│   │   │   ├── floating.tr2
│   │   │   ├── house.tr2
│   │   │   ├── icecave.tr2
│   │   │   ├── keel.tr2
│   │   │   ├── living.tr2
│   │   │   ├── monastry.tr2
│   │   │   ├── opera.tr2
│   │   │   ├── platform.tr2
│   │   │   ├── rig.tr2
│   │   │   ├── skidoo.tr2
│   │   │   ├── title.tr2
│   │   │   ├── unwater.tr2
│   │   │   ├── venice.tr2
│   │   │   ├── wall.tr2
│   │   │   └── xian.tr2
│   │   ├── music
│   │   │   ├── 2.mp3
│   │   │   ├── 3.mp3
│   │   │   ├── 4.mp3
│   │   │   ├── 5.mp3
│   │   │   ├── 6.mp3
│   │   │   ├── 7.mp3
│   │   │   ├── 8.mp3
│   │   │   ├── 9.mp3
│   │   │   ├── 10.mp3
│   │   │   ├── 11.mp3
│   │   │   ├── 12.mp3
│   │   │   ├── 13.mp3
│   │   │   ├── 14.mp3
│   │   │   ├── 15.mp3
│   │   │   ├── 16.mp3
│   │   │   ├── 17.mp3
│   │   │   ├── 18.mp3
│   │   │   ├── 19.mp3
│   │   │   ├── 20.mp3
│   │   │   ├── 21.mp3
│   │   │   ├── 22.mp3
│   │   │   ├── 23.mp3
│   │   │   ├── 24.mp3
│   │   │   ├── 25.mp3
│   │   │   ├── 26.mp3
│   │   │   ├── 27.mp3
│   │   │   ├── 28.mp3
│   │   │   ├── 29.mp3
│   │   │   ├── 30.mp3
│   │   │   ├── 31.mp3
│   │   │   ├── 32.mp3
│   │   │   ├── 33.mp3
│   │   │   ├── 34.mp3
│   │   │   ├── 35.mp3
│   │   │   ├── 36.mp3
│   │   │   ├── 37.mp3
│   │   │   ├── 38.mp3
│   │   │   ├── 39.mp3
│   │   │   ├── 40.mp3
│   │   │   ├── 41.mp3
│   │   │   ├── 42.mp3
│   │   │   ├── 43.mp3
│   │   │   ├── 44.mp3
│   │   │   ├── 45.mp3
│   │   │   ├── 46.mp3
│   │   │   ├── 47.mp3
│   │   │   ├── 48.mp3
│   │   │   ├── 49.mp3
│   │   │   ├── 50.mp3
│   │   │   ├── 51.mp3
│   │   │   ├── 52.mp3
│   │   │   ├── 53.mp3
│   │   │   ├── 54.mp3
│   │   │   ├── 55.mp3
│   │   │   ├── 56.mp3
│   │   │   ├── 57.mp3
│   │   │   ├── 58.mp3
│   │   │   ├── 59.mp3
│   │   │   ├── 60.mp3
│   │   │   └── 61.mp3
│   │   ├── scripts
│   │   │   ├── _game.lua
│   │   │   ├── assault.lua
│   │   │   ├── cut3.lua
│   │   │   ├── floating.lua
│   │   │   ├── house.lua
│   │   │   └── monastry.lua
│   │   ├── catalog_item_actions.csv
│   │   ├── catalog_lara_anims.csv
│   │   ├── catalog_lara_states.csv
│   │   ├── catalog_music.csv
│   │   ├── catalog_objects.csv
│   │   ├── catalog_samples.csv
│   │   ├── gameflow.json5
│   │   ├── inv_ring.json5
│   │   ├── main.sfx
│   │   ├── strings-de.json5
│   │   ├── strings-en-gb.json5
│   │   ├── strings-es.json5
│   │   ├── strings-fr.json5
│   │   ├── strings-gd.json5
│   │   ├── strings-it.json5
│   │   ├── strings-pl.json5
│   │   ├── strings-ru.json5
│   │   ├── strings-uk.json5
│   │   ├── strings.json5
│   │   └── weapons.json5
│   ├── tr2-gm
│   │   ├── images
│   │   │   ├── 3x2
│   │   │   │   ├── credit00_gm.webp
│   │   │   │   ├── credit07_gm.webp
│   │   │   │   ├── gm_level1.webp
│   │   │   │   ├── gm_level2.webp
│   │   │   │   ├── gm_level3.webp
│   │   │   │   ├── gm_level4.webp
│   │   │   │   ├── gm_level5.webp
│   │   │   │   ├── legal_eu_gm.webp
│   │   │   │   ├── legal_us_gm.webp
│   │   │   │   ├── title_eu_gm.webp
│   │   │   │   └── title_us_gm.webp
│   │   │   ├── 4x3
│   │   │   │   ├── credit00_gm.webp
│   │   │   │   ├── credit07_gm.webp
│   │   │   │   ├── gm_level1.webp
│   │   │   │   ├── gm_level2.webp
│   │   │   │   ├── gm_level3.webp
│   │   │   │   ├── gm_level4.webp
│   │   │   │   ├── gm_level5.webp
│   │   │   │   ├── legal_eu_gm.webp
│   │   │   │   ├── legal_us_gm.webp
│   │   │   │   ├── title_eu_gm.webp
│   │   │   │   └── title_us_gm.webp
│   │   │   ├── og
│   │   │   │   └── pc
│   │   │   │       ├── credit00_gm.webp
│   │   │   │       ├── credit07_gm.webp
│   │   │   │       ├── title_eu_gm.webp
│   │   │   │       └── title_us_gm.webp
│   │   │   ├── credit00_gm.webp
│   │   │   ├── credit07_gm.webp
│   │   │   ├── gm_level1.webp
│   │   │   ├── gm_level2.webp
│   │   │   ├── gm_level3.webp
│   │   │   ├── gm_level4.webp
│   │   │   ├── gm_level5.webp
│   │   │   ├── legal_eu_gm.webp
│   │   │   ├── legal_us_gm.webp
│   │   │   ├── title_eu_gm.webp
│   │   │   └── title_us_gm.webp
│   │   ├── levels
│   │   │   ├── level1.tr2
│   │   │   ├── level2.tr2
│   │   │   ├── level3.tr2
│   │   │   ├── level4.tr2
│   │   │   ├── level5.tr2
│   │   │   └── title.tr2
│   │   ├── scripts
│   │   │   ├── _game.lua
│   │   │   ├── level1.lua
│   │   │   ├── level3.lua
│   │   │   └── level4.lua
│   │   ├── gameflow.json5
│   │   ├── main.sfx
│   │   ├── strings-de.json5
│   │   ├── strings-es.json5
│   │   ├── strings-fr.json5
│   │   ├── strings-gd.json5
│   │   ├── strings-it.json5
│   │   ├── strings-pl.json5
│   │   ├── strings-ru.json5
│   │   ├── strings-uk.json5
│   │   └── strings.json5
│   ├── tr2-level
│   │   ├── gameflow.json5
│   │   ├── strings-de.json5
│   │   ├── strings-es.json5
│   │   ├── strings-fr.json5
│   │   ├── strings-gd.json5
│   │   ├── strings-it.json5
│   │   ├── strings-pl.json5
│   │   ├── strings-ru.json5
│   │   ├── strings-uk.json5
│   │   └── strings.json5
│   ├── tr3
│   │   ├── audio
│   │   │   └── cdaudio.wad
│   │   ├── cuts
│   │   │   ├── cut1.tr2
│   │   │   ├── cut2.tr2
│   │   │   ├── cut3.tr2
│   │   │   ├── cut4.tr2
│   │   │   ├── cut5.tr2
│   │   │   ├── cut6.tr2
│   │   │   ├── cut7.tr2
│   │   │   ├── cut8.tr2
│   │   │   ├── cut9.tr2
│   │   │   ├── cut11.tr2
│   │   │   └── cut12.tr2
│   │   ├── fmv
│   │   │   ├── crsh_eng.rpl
│   │   │   ├── endgame.rpl
│   │   │   ├── intr_eng.rpl
│   │   │   ├── logo.rpl
│   │   │   └── sail_eng.rpl
│   │   ├── images
│   │   │   ├── 3x2
│   │   │   │   ├── antarc.webp
│   │   │   │   ├── credit01.webp
│   │   │   │   ├── credit02.webp
│   │   │   │   ├── credit03.webp
│   │   │   │   ├── credit04.webp
│   │   │   │   ├── credit05.webp
│   │   │   │   ├── credit06.webp
│   │   │   │   ├── credit07.webp
│   │   │   │   ├── credit08.webp
│   │   │   │   ├── credit09.webp
│   │   │   │   ├── house.webp
│   │   │   │   ├── india.webp
│   │   │   │   ├── legal_eu.webp
│   │   │   │   ├── legal_us.webp
│   │   │   │   ├── london.webp
│   │   │   │   ├── nevada.webp
│   │   │   │   ├── southpac.webp
│   │   │   │   ├── theend2.webp
│   │   │   │   ├── theend.webp
│   │   │   │   ├── title_eu.webp
│   │   │   │   └── title_us.webp
│   │   │   ├── 4x3
│   │   │   │   ├── antarc.webp
│   │   │   │   ├── credit01.webp
│   │   │   │   ├── credit02.webp
│   │   │   │   ├── credit03.webp
│   │   │   │   ├── credit04.webp
│   │   │   │   ├── credit05.webp
│   │   │   │   ├── credit06.webp
│   │   │   │   ├── credit07.webp
│   │   │   │   ├── credit08.webp
│   │   │   │   ├── credit09.webp
│   │   │   │   ├── house.webp
│   │   │   │   ├── india.webp
│   │   │   │   ├── legal_eu.webp
│   │   │   │   ├── legal_us.webp
│   │   │   │   ├── london.webp
│   │   │   │   ├── nevada.webp
│   │   │   │   ├── southpac.webp
│   │   │   │   ├── theend2.webp
│   │   │   │   ├── theend.webp
│   │   │   │   ├── title_eu.webp
│   │   │   │   └── title_us.webp
│   │   │   ├── og
│   │   │   │   └── pc
│   │   │   │       ├── antarc.webp
│   │   │   │       ├── credit01.webp
│   │   │   │       ├── credit02.webp
│   │   │   │       ├── credit03.webp
│   │   │   │       ├── credit04.webp
│   │   │   │       ├── credit05.webp
│   │   │   │       ├── credit06.webp
│   │   │   │       ├── credit07.webp
│   │   │   │       ├── credit08.webp
│   │   │   │       ├── credit09.webp
│   │   │   │       ├── house.webp
│   │   │   │       ├── india.webp
│   │   │   │       ├── legal_eu.webp
│   │   │   │       ├── legal_us.webp
│   │   │   │       ├── london.webp
│   │   │   │       ├── nevada.webp
│   │   │   │       ├── southpac.webp
│   │   │   │       ├── theend2.webp
│   │   │   │       ├── theend.webp
│   │   │   │       ├── title_eu.webp
│   │   │   │       └── title_us.webp
│   │   │   ├── antarc.webp
│   │   │   ├── credit01.webp
│   │   │   ├── credit02.webp
│   │   │   ├── credit03.webp
│   │   │   ├── credit04.webp
│   │   │   ├── credit05.webp
│   │   │   ├── credit06.webp
│   │   │   ├── credit07.webp
│   │   │   ├── credit08.webp
│   │   │   ├── credit09.webp
│   │   │   ├── house.webp
│   │   │   ├── india.webp
│   │   │   ├── legal_eu.webp
│   │   │   ├── legal_us.webp
│   │   │   ├── london.webp
│   │   │   ├── nevada.webp
│   │   │   ├── southpac.webp
│   │   │   ├── theend2.webp
│   │   │   ├── theend.webp
│   │   │   ├── title_eu.webp
│   │   │   └── title_us.webp
│   │   ├── injections
│   │   │   ├── alarm_sfx
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   └── mod.txt
│   │   │   ├── aldwych_demo
│   │   │   │   ├── demo_data.bin
│   │   │   │   └── mod.txt
│   │   │   ├── aldwych_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── animating_bounds
│   │   │   │   ├── aldwych.txt
│   │   │   │   ├── area51.txt
│   │   │   │   ├── cliff.txt
│   │   │   │   ├── coastal.txt
│   │   │   │   ├── compound.txt
│   │   │   │   ├── crash.txt
│   │   │   │   ├── ganges.txt
│   │   │   │   ├── luds.txt
│   │   │   │   ├── mines.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── nevada.txt
│   │   │   │   ├── stpaul.txt
│   │   │   │   ├── thames.txt
│   │   │   │   └── undersea.txt
│   │   │   ├── antarc_airlock
│   │   │   │   └── mod.txt
│   │   │   ├── antarc_door134_frames
│   │   │   │   ├── frame_replace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── antarc_sky
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── antarc_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   └── mod.txt
│   │   │   ├── antarc_wheel_frames
│   │   │   │   ├── frame_replace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── area51_sky
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── bat_sprites
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── binoculars
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   └── mod.txt
│   │   │   ├── cavern_door131_frames
│   │   │   │   ├── frame_replace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── cavern_sky
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── city_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   └── mod.txt
│   │   │   ├── cliff_door132_frames
│   │   │   │   ├── frame_replace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── coastal_airlock
│   │   │   │   └── mod.txt
│   │   │   ├── coastal_sky
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── coastal_spike_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── coastal_wheel_frames
│   │   │   │   ├── frame_replace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── common_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── compound_cine
│   │   │   │   ├── cinematic_frames.bin
│   │   │   │   └── mod.txt
│   │   │   ├── controls_models
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── crash_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── crash_sky
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── crystal
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── crystals
│   │   │   │   ├── cliff.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── reunion.txt
│   │   │   │   ├── scotland.txt
│   │   │   │   ├── undersea.txt
│   │   │   │   ├── willsden.txt
│   │   │   │   └── zoo.txt
│   │   │   ├── cut1_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut2_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut3_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut4_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut5_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut5_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── cut6_setup
│   │   │   │   ├── content.wad2
│   │   │   │   ├── floor_edits.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   └── mod.txt
│   │   │   ├── cut7_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut8_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut9_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── cut11_setup
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── cut12_setup
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── drill_collision
│   │   │   │   └── mod.txt
│   │   │   ├── fd
│   │   │   │   ├── aldwych.txt
│   │   │   │   ├── coastal.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── scotland.txt
│   │   │   │   ├── tinnos.txt
│   │   │   │   └── undersea.txt
│   │   │   ├── fish_sprites
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── flames
│   │   │   │   ├── mod.txt
│   │   │   │   ├── reunion.txt
│   │   │   │   └── tinnos.txt
│   │   │   ├── flamethrower_sfx
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   └── mod.txt
│   │   │   ├── floor_data_fixes
│   │   │   │   ├── antarc.txt
│   │   │   │   ├── cavern.txt
│   │   │   │   ├── compound.txt
│   │   │   │   ├── gym.txt
│   │   │   │   ├── jungle.txt
│   │   │   │   ├── luds.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── thames.txt
│   │   │   ├── font
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── ganges_demo
│   │   │   │   ├── demo_data.bin
│   │   │   │   └── mod.txt
│   │   │   ├── ganges_door131_frames
│   │   │   │   ├── frame_replace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── globe_model
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── gym_sky
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── gym_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── room_edit_meta.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── hiss_sfx
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   └── mod.txt
│   │   │   ├── india_sky
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── infada_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── inv_background
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── item_rotation_fixes
│   │   │   │   ├── mod.txt
│   │   │   │   └── temple.txt
│   │   │   ├── jungle_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── lara_animations
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_extra
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_guns
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   └── 0003.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_gym_guns
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   ├── 0005.wav
│   │   │   │   │   ├── 0006.wav
│   │   │   │   │   ├── 0007.wav
│   │   │   │   │   ├── 0008.wav
│   │   │   │   │   ├── 0009.wav
│   │   │   │   │   ├── 0010.wav
│   │   │   │   │   ├── 0011.wav
│   │   │   │   │   ├── 0012.wav
│   │   │   │   │   ├── 0013.wav
│   │   │   │   │   └── 0014.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_outfits
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   └── 0004.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_rifle_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── london_sky
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── luds_diver_animation
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── madubu_spike_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── menu_artefacts
│   │   │   │   ├── frame_replace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── menu_artefacts_london
│   │   │   │   ├── frame_replace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── mines_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── floor_edits.txt
│   │   │   │   ├── frames.txt
│   │   │   │   ├── mesh_edits.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── room_edit_meta.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── misc_sprites
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── nevada_demo
│   │   │   │   ├── demo_data.bin
│   │   │   │   ├── frames.txt
│   │   │   │   └── mod.txt
│   │   │   ├── nevada_door132_frames
│   │   │   │   ├── frame_replace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── nevada_sky
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── patrol
│   │   │   │   ├── area51.txt
│   │   │   │   ├── compound.txt
│   │   │   │   └── mod.txt
│   │   │   ├── pda_model
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── pickup_aid
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── pickup_meshes
│   │   │   │   ├── cavern.txt
│   │   │   │   ├── mod.txt
│   │   │   │   └── puna.txt
│   │   │   ├── pipeman_sfx
│   │   │   │   └── mod.txt
│   │   │   ├── rapids_sky
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── scotland_sky
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── sparks_gfx
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── stpaul_textures
│   │   │   │   ├── content.wad2
│   │   │   │   ├── frames.txt
│   │   │   │   └── mod.txt
│   │   │   ├── texture_fixes
│   │   │   │   ├── area51
│   │   │   │   │   └── textures
│   │   │   │   │       └── overwrite_0000.png
│   │   │   │   ├── compound
│   │   │   │   │   └── textures
│   │   │   │   │       └── overwrite_0000.png
│   │   │   │   ├── aldwych.txt
│   │   │   │   ├── area51.txt
│   │   │   │   ├── cavern.txt
│   │   │   │   ├── caves.txt
│   │   │   │   ├── cliff.txt
│   │   │   │   ├── coastal.txt
│   │   │   │   ├── compound.txt
│   │   │   │   ├── crash.txt
│   │   │   │   ├── ganges.txt
│   │   │   │   ├── luds.txt
│   │   │   │   ├── madubu.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── nevada.txt
│   │   │   │   ├── puna.txt
│   │   │   │   ├── reunion.txt
│   │   │   │   ├── scotland.txt
│   │   │   │   ├── temple.txt
│   │   │   │   ├── thames.txt
│   │   │   │   ├── title.txt
│   │   │   │   ├── undersea.txt
│   │   │   │   └── willsden.txt
│   │   │   ├── tinnos_cameras
│   │   │   │   └── mod.txt
│   │   │   ├── tinnos_textures
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── train
│   │   │   │   ├── mod.txt
│   │   │   │   ├── undersea.txt
│   │   │   │   └── zoo.txt
│   │   │   ├── undersea_animating_ext
│   │   │   │   └── mod.txt
│   │   │   ├── undersea_objects
│   │   │   │   └── mod.txt
│   │   │   ├── undersea_pickup_meshes
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── undersea_wheel_frames
│   │   │   │   ├── frame_replace.txt
│   │   │   │   └── mod.txt
│   │   │   ├── water_sfx
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   └── mod.txt
│   │   │   ├── willsden_heli
│   │   │   │   └── mod.txt
│   │   │   ├── winston_model
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   ├── 0004.wav
│   │   │   │   │   ├── 0005.wav
│   │   │   │   │   ├── 0006.wav
│   │   │   │   │   ├── 0007.wav
│   │   │   │   │   ├── 0008.wav
│   │   │   │   │   ├── 0009.wav
│   │   │   │   │   ├── 0010.wav
│   │   │   │   │   ├── 0011.wav
│   │   │   │   │   ├── 0012.wav
│   │   │   │   │   ├── 0013.wav
│   │   │   │   │   └── 0014.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   └── zoo_textures
│   │   │       ├── content.wad2
│   │   │       ├── floor_edits.txt
│   │   │       ├── mesh_edits.txt
│   │   │       ├── mod.txt
│   │   │       └── room_edits.txt
│   │   ├── levels
│   │   │   ├── antarc.tr2
│   │   │   ├── area51.tr2
│   │   │   ├── chamber.tr2
│   │   │   ├── city.tr2
│   │   │   ├── compound.tr2
│   │   │   ├── crash.tr2
│   │   │   ├── house.tr2
│   │   │   ├── jungle.tr2
│   │   │   ├── mines.tr2
│   │   │   ├── nevada.tr2
│   │   │   ├── office.tr2
│   │   │   ├── quadchas.tr2
│   │   │   ├── rapids.tr2
│   │   │   ├── roofs.tr2
│   │   │   ├── sewer.tr2
│   │   │   ├── shore.tr2
│   │   │   ├── stpaul.tr2
│   │   │   ├── temple.tr2
│   │   │   ├── title.tr2
│   │   │   ├── tonyboss.tr2
│   │   │   ├── tower.tr2
│   │   │   └── triboss.tr2
│   │   ├── modules
│   │   │   └── quest_items.lua
│   │   ├── scripts
│   │   │   ├── _game.lua
│   │   │   ├── antarc.lua
│   │   │   ├── area51.lua
│   │   │   ├── chamber.lua
│   │   │   ├── city.lua
│   │   │   ├── compound.lua
│   │   │   ├── crash.lua
│   │   │   ├── cut3.lua
│   │   │   ├── cut8.lua
│   │   │   ├── house.lua
│   │   │   ├── jungle.lua
│   │   │   ├── mines.lua
│   │   │   ├── nevada.lua
│   │   │   ├── office.lua
│   │   │   ├── quadchas.lua
│   │   │   ├── rapids.lua
│   │   │   ├── roofs.lua
│   │   │   ├── sewer.lua
│   │   │   ├── shore.lua
│   │   │   ├── temple.lua
│   │   │   ├── tonyboss.lua
│   │   │   ├── tower.lua
│   │   │   └── triboss.lua
│   │   ├── catalog_item_actions.csv
│   │   ├── catalog_lara_anims.csv
│   │   ├── catalog_lara_states.csv
│   │   ├── catalog_music.csv
│   │   ├── catalog_objects.csv
│   │   ├── catalog_samples.csv
│   │   ├── gameflow.json5
│   │   ├── inv_ring.json5
│   │   ├── main.sfx
│   │   ├── strings-de.json5
│   │   ├── strings-es.json5
│   │   ├── strings-fr.json5
│   │   ├── strings-gd.json5
│   │   ├── strings-it.json5
│   │   ├── strings-pl.json5
│   │   ├── strings-ru.json5
│   │   ├── strings-uk.json5
│   │   ├── strings.json5
│   │   ├── tombpc.dat
│   │   └── weapons.json5
│   ├── tr3-la
│   │   ├── images
│   │   │   ├── 3x2
│   │   │   │   ├── chunnel.webp
│   │   │   │   ├── credit01_eu_la.webp
│   │   │   │   ├── credit01_us_la.webp
│   │   │   │   ├── credit02_la.webp
│   │   │   │   ├── credit03_la.webp
│   │   │   │   ├── credit04_la.webp
│   │   │   │   ├── credit05_la.webp
│   │   │   │   ├── credit06_la.webp
│   │   │   │   ├── credit07_la.webp
│   │   │   │   ├── credit08_la.webp
│   │   │   │   ├── credit09_la.webp
│   │   │   │   ├── highland.webp
│   │   │   │   ├── legal_eu_la.webp
│   │   │   │   ├── legal_us_la.webp
│   │   │   │   ├── slinc.webp
│   │   │   │   ├── theend2_la.webp
│   │   │   │   ├── theend_la.webp
│   │   │   │   ├── title_eu_la.webp
│   │   │   │   ├── title_us_la.webp
│   │   │   │   ├── undersea.webp
│   │   │   │   ├── willard.webp
│   │   │   │   └── zoo.webp
│   │   │   ├── 4x3
│   │   │   │   ├── chunnel.webp
│   │   │   │   ├── credit01_eu_la.webp
│   │   │   │   ├── credit01_us_la.webp
│   │   │   │   ├── credit02_la.webp
│   │   │   │   ├── credit03_la.webp
│   │   │   │   ├── credit04_la.webp
│   │   │   │   ├── credit05_la.webp
│   │   │   │   ├── credit06_la.webp
│   │   │   │   ├── credit07_la.webp
│   │   │   │   ├── credit08_la.webp
│   │   │   │   ├── credit09_la.webp
│   │   │   │   ├── highland.webp
│   │   │   │   ├── legal_eu_la.webp
│   │   │   │   ├── legal_us_la.webp
│   │   │   │   ├── slinc.webp
│   │   │   │   ├── title_eu_la.webp
│   │   │   │   ├── title_us_la.webp
│   │   │   │   ├── undersea.webp
│   │   │   │   ├── willard.webp
│   │   │   │   └── zoo.webp
│   │   │   ├── og
│   │   │   │   └── pc
│   │   │   │       ├── chunnel.webp
│   │   │   │       ├── credit01_us_la.webp
│   │   │   │       ├── credit02_la.webp
│   │   │   │       ├── credit03_la.webp
│   │   │   │       ├── credit04_la.webp
│   │   │   │       ├── credit05_la.webp
│   │   │   │       ├── credit06_la.webp
│   │   │   │       ├── credit07_la.webp
│   │   │   │       ├── credit08_la.webp
│   │   │   │       ├── credit09_la.webp
│   │   │   │       ├── highland.webp
│   │   │   │       ├── legal_eu_la.webp
│   │   │   │       ├── slinc.webp
│   │   │   │       ├── theend_la.webp
│   │   │   │       ├── title_eu_la.webp
│   │   │   │       ├── undersea.webp
│   │   │   │       ├── willard.webp
│   │   │   │       └── zoo.webp
│   │   │   ├── chunnel.webp
│   │   │   ├── credit01_eu_la.webp
│   │   │   ├── credit01_us_la.webp
│   │   │   ├── credit02_la.webp
│   │   │   ├── credit03_la.webp
│   │   │   ├── credit04_la.webp
│   │   │   ├── credit05_la.webp
│   │   │   ├── credit06_la.webp
│   │   │   ├── credit07_la.webp
│   │   │   ├── credit08_la.webp
│   │   │   ├── credit09_la.webp
│   │   │   ├── highland.webp
│   │   │   ├── legal_eu_la.webp
│   │   │   ├── legal_us_la.webp
│   │   │   ├── slinc.webp
│   │   │   ├── theend2_la.webp
│   │   │   ├── theend_la.webp
│   │   │   ├── title_eu_la.webp
│   │   │   ├── title_us_la.webp
│   │   │   ├── undersea.webp
│   │   │   ├── willard.webp
│   │   │   └── zoo.webp
│   │   ├── levels
│   │   │   ├── chunnel.tr2
│   │   │   ├── scotland.tr2
│   │   │   ├── slinc.tr2
│   │   │   ├── title.tr2
│   │   │   ├── undersea.tr2
│   │   │   ├── willsden.tr2
│   │   │   └── zoo.tr2
│   │   ├── scripts
│   │   │   ├── _game.lua
│   │   │   ├── chunnel.lua
│   │   │   ├── scotland.lua
│   │   │   ├── slinc.lua
│   │   │   ├── undersea.lua
│   │   │   └── zoo.lua
│   │   ├── gameflow.json5
│   │   ├── main.sfx
│   │   ├── strings-de.json5
│   │   ├── strings-es.json5
│   │   ├── strings-fr.json5
│   │   ├── strings-gd.json5
│   │   ├── strings-it.json5
│   │   ├── strings-pl.json5
│   │   ├── strings-ru.json5
│   │   ├── strings-uk.json5
│   │   └── strings.json5
│   ├── tr3-level
│   │   ├── gameflow.json5
│   │   ├── strings-de.json5
│   │   ├── strings-es.json5
│   │   ├── strings-fr.json5
│   │   ├── strings-gd.json5
│   │   ├── strings-it.json5
│   │   ├── strings-pl.json5
│   │   ├── strings-ru.json5
│   │   ├── strings-uk.json5
│   │   └── strings.json5
│   ├── tr4
│   │   ├── injections
│   │   │   ├── animating_bounds
│   │   │   │   ├── burial.txt
│   │   │   │   ├── guardian.txt
│   │   │   │   └── mod.txt
│   │   │   ├── burial_textures
│   │   │   │   ├── textures
│   │   │   │   │   └── overwrite_0000.png
│   │   │   │   ├── content.wad2
│   │   │   │   ├── mod.txt
│   │   │   │   └── room_edits.txt
│   │   │   ├── controls_models
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── floor_data_fixes
│   │   │   │   ├── angkor.txt
│   │   │   │   ├── burial.txt
│   │   │   │   ├── guardian.txt
│   │   │   │   ├── karnak.txt
│   │   │   │   ├── lake.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── race.txt
│   │   │   │   ├── seth.txt
│   │   │   │   └── valley.txt
│   │   │   ├── font
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── guide_gun
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── henchman_jeep
│   │   │   │   └── mod.txt
│   │   │   ├── hypostyle_jeep
│   │   │   │   └── mod.txt
│   │   │   ├── inventory_models
│   │   │   │   ├── samples
│   │   │   │   │   └── 0000.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_animations
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── lara_outfits
│   │   │   │   ├── samples
│   │   │   │   │   ├── 0000.wav
│   │   │   │   │   ├── 0001.wav
│   │   │   │   │   ├── 0002.wav
│   │   │   │   │   ├── 0003.wav
│   │   │   │   │   └── 0004.wav
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── mastabas_torch
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── pickup_aid
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── semerkhet_bolt
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── shadow_sprite
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── shell_casings
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── sparks_gfx
│   │   │   │   ├── content.wad2
│   │   │   │   └── mod.txt
│   │   │   ├── texture_fixes
│   │   │   │   ├── alexandria.txt
│   │   │   │   ├── angkor.txt
│   │   │   │   ├── guardian.txt
│   │   │   │   ├── hypostyle.txt
│   │   │   │   ├── karnak.txt
│   │   │   │   ├── kv5.txt
│   │   │   │   ├── mod.txt
│   │   │   │   ├── race.txt
│   │   │   │   ├── semerkhet.txt
│   │   │   │   ├── seth.txt
│   │   │   │   └── valley.txt
│   │   │   └── title_textures
│   │   │       ├── textures
│   │   │       │   └── overwrite_0000.png
│   │   │       ├── content.wad2
│   │   │       ├── floor_edits.txt
│   │   │       ├── mesh_edits.txt
│   │   │       └── mod.txt
│   │   ├── modules
│   │   │   ├── cutscenes.lua
│   │   │   ├── expanding_blocks.lua
│   │   │   ├── fog.lua
│   │   │   ├── inv_setup.lua
│   │   │   ├── logo.lua
│   │   │   ├── race_timer.lua
│   │   │   └── start_screen.lua
│   │   ├── scripts
│   │   │   ├── _game.lua
│   │   │   ├── alexhub2.lua
│   │   │   ├── alexhub.lua
│   │   │   ├── ang_race.lua
│   │   │   ├── angkor1.lua
│   │   │   ├── bikebit.lua
│   │   │   ├── citnew.lua
│   │   │   ├── cortyard.lua
│   │   │   ├── csplit1.lua
│   │   │   ├── csplit2.lua
│   │   │   ├── hall.lua
│   │   │   ├── highstrt.lua
│   │   │   ├── jeepchas.lua
│   │   │   ├── jeepchs2.lua
│   │   │   ├── joby1a.lua
│   │   │   ├── joby2.lua
│   │   │   ├── joby3a.lua
│   │   │   ├── joby3b.lua
│   │   │   ├── joby4a.lua
│   │   │   ├── joby4b.lua
│   │   │   ├── joby4c.lua
│   │   │   ├── joby5a.lua
│   │   │   ├── joby5b.lua
│   │   │   ├── joby5c.lua
│   │   │   ├── karnak1.lua
│   │   │   ├── lake.lua
│   │   │   ├── libend.lua
│   │   │   ├── library.lua
│   │   │   ├── lowstrt.lua
│   │   │   ├── nutrench.lua
│   │   │   ├── palaces2.lua
│   │   │   ├── palaces.lua
│   │   │   ├── semer2.lua
│   │   │   ├── semer.lua
│   │   │   ├── settomb1.lua
│   │   │   ├── settomb2.lua
│   │   │   ├── title.lua
│   │   │   └── train.lua
│   │   ├── catalog_item_actions.csv
│   │   ├── catalog_lara_anims.csv
│   │   ├── catalog_lara_states.csv
│   │   ├── catalog_music.csv
│   │   ├── catalog_music_files.csv
│   │   ├── catalog_objects.csv
│   │   ├── catalog_samples.csv
│   │   ├── gameflow.json5
│   │   ├── inv_ring.json5
│   │   ├── strings-de.json5
│   │   ├── strings-es.json5
│   │   ├── strings-fr.json5
│   │   ├── strings-gd.json5
│   │   ├── strings-it.json5
│   │   ├── strings-pl.json5
│   │   ├── strings-ru.json5
│   │   ├── strings-uk.json5
│   │   ├── strings.json5
│   │   └── weapons.json5
│   └── tr4-level
│       ├── gameflow.json5
│       ├── strings-de.json5
│       ├── strings-es.json5
│       ├── strings-fr.json5
│       ├── strings-gd.json5
│       ├── strings-it.json5
│       ├── strings-pl.json5
│       ├── strings-ru.json5
│       ├── strings-uk.json5
│       └── strings.json5
├── modules
│   ├── ui
│   │   ├── flat_menu
│   │   │   ├── arrows.lua
│   │   │   ├── death.lua
│   │   │   ├── init.lua
│   │   │   ├── items.lua
│   │   │   ├── list.lua
│   │   │   ├── options.lua
│   │   │   ├── pause.lua
│   │   │   ├── saves.lua
│   │   │   ├── sound.lua
│   │   │   ├── stats.lua
│   │   │   ├── strip.lua
│   │   │   ├── text.lua
│   │   │   └── title.lua
│   │   ├── hud
│   │   │   ├── overlay
│   │   │   │   ├── ammo.lua
│   │   │   │   ├── bars.lua
│   │   │   │   ├── init.lua
│   │   │   │   ├── photo_mode.lua
│   │   │   │   ├── pickups.lua
│   │   │   │   ├── place.lua
│   │   │   │   ├── readouts.lua
│   │   │   │   └── speedometer.lua
│   │   │   ├── assault.lua
│   │   │   └── legend.lua
│   │   ├── ring
│   │   │   ├── entries.lua
│   │   │   ├── init.lua
│   │   │   ├── motion.lua
│   │   │   ├── screen.lua
│   │   │   └── weapon.lua
│   │   ├── screens
│   │   │   ├── passport
│   │   │   │   ├── book.lua
│   │   │   │   ├── init.lua
│   │   │   │   ├── pages.lua
│   │   │   │   └── rows.lua
│   │   │   ├── stats
│   │   │   │   ├── box.lua
│   │   │   │   ├── counts.lua
│   │   │   │   ├── init.lua
│   │   │   │   └── rows.lua
│   │   │   ├── combine.lua
│   │   │   ├── examine.lua
│   │   │   ├── globe.lua
│   │   │   ├── level_view.lua
│   │   │   ├── pause.lua
│   │   │   ├── picture.lua
│   │   │   └── settings.lua
│   │   ├── settings
│   │   │   ├── color_editor.lua
│   │   │   ├── controls.lua
│   │   │   ├── dialog.lua
│   │   │   ├── editor.lua
│   │   │   ├── handlers.lua
│   │   │   ├── preset_tab.lua
│   │   │   ├── presets.lua
│   │   │   ├── rows.lua
│   │   │   └── tabs.lua
│   │   ├── widgets
│   │   │   ├── color.lua
│   │   │   ├── hold_button.lua
│   │   │   ├── loading_bar.lua
│   │   │   ├── requester.lua
│   │   │   ├── row_arrows.lua
│   │   │   ├── tab_switch.lua
│   │   │   ├── text_dialog.lua
│   │   │   └── window.lua
│   │   ├── accent.lua
│   │   ├── ammo.lua
│   │   ├── attachment.lua
│   │   ├── captions.lua
│   │   ├── compass.lua
│   │   ├── controls_model.lua
│   │   ├── delete_save.lua
│   │   ├── fade.lua
│   │   ├── level_start.lua
│   │   ├── menu.lua
│   │   ├── metrics.lua
│   │   ├── ring_hints.lua
│   │   ├── scroll.lua
│   │   ├── title_page.lua
│   │   └── value.lua
│   ├── ammo_cycle.lua
│   ├── inv_ring.lua
│   ├── ngplus.lua
│   ├── save_crystal.lua
│   ├── secret_music.lua
│   ├── timer.lua
│   ├── water_color.lua
│   └── weapons.lua
├── scripts
│   ├── bignasty
│   │   ├── bfg
│   │   │   ├── samples
│   │   │   │   ├── 0000.wav
│   │   │   │   └── 0001.wav
│   │   │   ├── content.wad2
│   │   │   └── mod.txt
│   │   └── init.lua
│   ├── ammo_cycle.lua
│   ├── inv_ring.lua
│   ├── secret_music.lua
│   ├── ui.lua
│   └── weapons.lua
└── TRX.exe</code></pre>
</details>

*\* Will not be present until the game has been launched.*

## Playing the game

- To play the last selected game or expansion, run `TRX.exe`.
- To launch a specific base game from a shortcut, use one of the following commands:
    - `TRX.exe --mod tr1`
    - `TRX.exe --mod tr2`
    - `TRX.exe --mod tr3`
- To launch a specific expansion pack from a shortcut, use one of the following commands:
    - `TRX.exe --mod tr1-ub`
    - `TRX.exe --mod tr2-gm`
    - `TRX.exe --mod tr3-la`

## Migrating from previous TRX installations

If TRX shows an error like `Mixed mod layout detected: found legacy mod data`,
your install contains a mix of the old layout and the new one. Older combined
builds stored mod definitions under `cfg/<game-id>/`, with the matching game
files in top-level folders such as `data/`, `fmv/`, `music/`, `audio/`, and
`cuts/`. Current combined builds keep each game together under
`games/<game-id>/`. That means each game now has its own directory, such as:

- `games/tr1/`
- `games/tr2/`
- `games/tr3/`

Inside each of those folders you will find the game's own files, for example
`levels/`, `fmv/`, `music/`, `audio/`, `cuts/`, and the mod's `gameflow.json5`. To fix the error:

1. Keep the shared `cfg/` directory from the current combined TRX build.
2. Remove any legacy per-game folders from `cfg/`, such as:
   - `cfg/tr1/`,
   - `cfg/tr1-demo-pc`,
   - `cfg/tr1-level/`,
   - `cfg/tr1-ub/`,
   - `cfg/tr2/`,
   - `cfg/tr2-gm/`,
   - `cfg/tr2-level/`,
   - `cfg/tr3/`,
   - `cfg/tr3-la/`,
   - `cfg/tr3-level/`.
3. Move or re-copy your original game files into the matching
   `games/<game-id>/` folders listed above.
4. Do not keep the same game in both places at once. For example, if you use
   `games/tr1/`, do not also keep `cfg/tr1/` and `data/`.

If you are updating from an older combined install, the simplest fix is usually
to start from a fresh extract of the latest TRX zip and then copy your original
game files into `games/<game-id>/` again.



# macOS

## Installing

1. Download the latest combined TRX installer image, for example,
   `TRX-1.6-Mac.dmg`. This filename will be used in examples forward, although
   the newest version may be different.

2. Mount the `.dmg` image.  
   Desktop: double-click `TRX-1.6-Mac.dmg` in Finder.  
   Terminal: `hdiutil attach TRX-1.6-Mac.dmg`.

3. Copy `TRX.app` to the Application folder.  
   Desktop: drag `TRX.app` to the Applications folder.  
   Terminal: `cp -R /Volumes/TRX/TRX.app /Applications/`

3. Run `TRX` from the Applications folder.  
   Desktop: double click `TRX` in the Application folder.  
   Terminal: `open /Applications/TRX.app`

   It is important to run the app first to allow macOS to verify the app bundle's signature.  
   The game should launch and allow playing Tomb Raider I PC Demo and Tomb
   Raider II: The Golden Mask expansion pack alone. This is expected at this
   point, as the game is still missing the original game files, shipping only
   with content that can be freely distributed.  

4. Copy original game files.  
   Desktop: find `TRX` in your Applications folder, right-click it and click "Show Package Contents". Then, copy your original game files into `Contents/Resources/games/<game-id>/`.  
   Terminal: `cp -R /path/to/original/game/files/...` `/Applications/TRX.app/Contents/Resources/games/<game-id>/`.

   Please refer to ["Manually copying original game files"](#manually-copying-original-game-files)
   section in this document to see where to put which file.

5. Unmount the installer  
   Terminal: `hdiutil detach /Volumes/TRX`

In case you see a popup "TRX is damaged" when you run the game, please run
`xattr -cr /Applications/TRX.app` in Terminal.

## Verifying the installation

Inside `TRX.app`, `Contents/Resources` should use the same combined layout as the Windows and Linux zip:

<details data-id="file-tree-mac">
<pre><code>.
└── Contents
    ├── Resources
    │   ├── cfg
    │   │   ├── presets
    │   │   │   ├── tr1-moveset.json5
    │   │   │   ├── tr1-pc.json5
    │   │   │   ├── tr1-ps1.json5
    │   │   │   ├── tr2-moveset.json5
    │   │   │   ├── tr2-pc.json5
    │   │   │   ├── tr2-ps1.json5
    │   │   │   ├── tr3-moveset.json5
    │   │   │   ├── tr3-pc.json5
    │   │   │   └── tr3-ps1.json5
    │   │   ├── shaders
    │   │   │   ├── 2d.glsl
    │   │   │   ├── billboard.glsl
    │   │   │   ├── common.glsl
    │   │   │   ├── fbo.glsl
    │   │   │   ├── fx_blit.glsl
    │   │   │   ├── lights.glsl
    │   │   │   ├── lights_common.glsl
    │   │   │   ├── lights_tr3.glsl
    │   │   │   ├── lights_tr4.glsl
    │   │   │   ├── lights_tr12.glsl
    │   │   │   ├── meshes.glsl
    │   │   │   ├── meshes_tr3.glsl
    │   │   │   ├── meshes_tr4.glsl
    │   │   │   ├── meshes_tr12.glsl
    │   │   │   ├── ui.glsl
    │   │   │   └── vertex_id.glsl
    │   │   ├── base_strings-de.json5
    │   │   ├── base_strings-en-gb.json5
    │   │   ├── base_strings-es.json5
    │   │   ├── base_strings-fr.json5
    │   │   ├── base_strings-gd.json5
    │   │   ├── base_strings-it.json5
    │   │   ├── base_strings-pl.json5
    │   │   ├── base_strings-ru.json5
    │   │   ├── base_strings-uk.json5
    │   │   ├── base_strings.json5
    │   │   ├── object_combos.json5
    │   │   ├── object_families.json5
    │   │   ├── object_links.json5
    │   │   ├── outfits.json5
    │   │   ├── poses.json5
    │   │   ├── shell.json5*
    │   │   ├── TR1X.json5*
    │   │   ├── TR2X.json5*
    │   │   ├── TR3X.json5*
    │   │   └── ui.json5
    │   ├── games
    │   │   ├── tr1
    │   │   │   ├── fmv
    │   │   │   │   ├── cafe.rpl
    │   │   │   │   ├── canyon.rpl
    │   │   │   │   ├── core.avi
    │   │   │   │   ├── end.rpl
    │   │   │   │   ├── escape.rpl
    │   │   │   │   ├── lift.rpl
    │   │   │   │   ├── mansion.rpl
    │   │   │   │   ├── prison.rpl
    │   │   │   │   ├── pyramid.rpl
    │   │   │   │   ├── snow.rpl
    │   │   │   │   └── vision.rpl
    │   │   │   ├── images
    │   │   │   │   ├── og
    │   │   │   │   │   ├── pc
    │   │   │   │   │   │   ├── credits_1.webp
    │   │   │   │   │   │   ├── credits_2.webp
    │   │   │   │   │   │   ├── credits_3.webp
    │   │   │   │   │   │   ├── eidos.webp
    │   │   │   │   │   │   ├── end.webp
    │   │   │   │   │   │   ├── install.webp
    │   │   │   │   │   │   └── title.webp
    │   │   │   │   │   └── ps1
    │   │   │   │   │       ├── atlantis.webp
    │   │   │   │   │       ├── credits_ps1.webp
    │   │   │   │   │       ├── egypt.webp
    │   │   │   │   │       ├── eidos.webp
    │   │   │   │   │       ├── end.webp
    │   │   │   │   │       ├── greece.webp
    │   │   │   │   │       ├── gym.webp
    │   │   │   │   │       ├── peru.webp
    │   │   │   │   │       └── title.webp
    │   │   │   │   ├── atlantis.webp
    │   │   │   │   ├── credits_1.webp
    │   │   │   │   ├── credits_2.webp
    │   │   │   │   ├── credits_3.webp
    │   │   │   │   ├── credits_3_alt.webp
    │   │   │   │   ├── credits_ps1.webp
    │   │   │   │   ├── egypt.webp
    │   │   │   │   ├── eidos.webp
    │   │   │   │   ├── end.webp
    │   │   │   │   ├── greece.webp
    │   │   │   │   ├── greece_saturn.webp
    │   │   │   │   ├── gym.webp
    │   │   │   │   ├── install.webp
    │   │   │   │   ├── peru.webp
    │   │   │   │   ├── title.webp
    │   │   │   │   └── title_og_alt.webp
    │   │   │   ├── injections
    │   │   │   │   ├── atlantis_door_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   └── 0001.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── atlantis_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   ├── overwrite_0000.png
    │   │   │   │   │   │   └── overwrite_0001.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── room_edit_meta.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── binoculars
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── bubbles
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cameras
    │   │   │   │   │   ├── cat.txt
    │   │   │   │   │   ├── egypt.txt
    │   │   │   │   │   ├── mines.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cat_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   ├── overwrite_0000.png
    │   │   │   │   │   │   ├── overwrite_0001.png
    │   │   │   │   │   │   ├── overwrite_0002.png
    │   │   │   │   │   │   ├── overwrite_0003.png
    │   │   │   │   │   │   └── overwrite_0004.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── room_edits.txt
    │   │   │   │   │   └── texture_edits.txt
    │   │   │   │   ├── cistern_plants
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cistern_skybox
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── colosseum_skybox
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── floor_edits.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── controls_models
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── crystal
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── crystals
    │   │   │   │   │   ├── cat.txt
    │   │   │   │   │   ├── egypt.txt
    │   │   │   │   │   ├── hive.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── stronghold.txt
    │   │   │   │   ├── cut1_setup
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   ├── 0005.wav
    │   │   │   │   │   │   ├── 0006.wav
    │   │   │   │   │   │   ├── 0007.wav
    │   │   │   │   │   │   ├── 0008.wav
    │   │   │   │   │   │   ├── 0009.wav
    │   │   │   │   │   │   ├── 0010.wav
    │   │   │   │   │   │   ├── 0011.wav
    │   │   │   │   │   │   ├── 0012.wav
    │   │   │   │   │   │   ├── 0013.wav
    │   │   │   │   │   │   ├── 0014.wav
    │   │   │   │   │   │   ├── 0015.wav
    │   │   │   │   │   │   ├── 0016.wav
    │   │   │   │   │   │   ├── 0017.wav
    │   │   │   │   │   │   ├── 0018.wav
    │   │   │   │   │   │   ├── 0019.wav
    │   │   │   │   │   │   ├── 0020.wav
    │   │   │   │   │   │   ├── 0021.wav
    │   │   │   │   │   │   ├── 0022.wav
    │   │   │   │   │   │   ├── 0023.wav
    │   │   │   │   │   │   ├── 0024.wav
    │   │   │   │   │   │   ├── 0025.wav
    │   │   │   │   │   │   ├── 0026.wav
    │   │   │   │   │   │   ├── 0027.wav
    │   │   │   │   │   │   ├── 0028.wav
    │   │   │   │   │   │   ├── 0029.wav
    │   │   │   │   │   │   ├── 0030.wav
    │   │   │   │   │   │   ├── 0031.wav
    │   │   │   │   │   │   ├── 0032.wav
    │   │   │   │   │   │   ├── 0033.wav
    │   │   │   │   │   │   ├── 0034.wav
    │   │   │   │   │   │   ├── 0035.wav
    │   │   │   │   │   │   ├── 0036.wav
    │   │   │   │   │   │   ├── 0037.wav
    │   │   │   │   │   │   ├── 0038.wav
    │   │   │   │   │   │   ├── 0039.wav
    │   │   │   │   │   │   └── 0040.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut2_setup
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   ├── 0005.wav
    │   │   │   │   │   │   ├── 0006.wav
    │   │   │   │   │   │   ├── 0007.wav
    │   │   │   │   │   │   ├── 0008.wav
    │   │   │   │   │   │   ├── 0009.wav
    │   │   │   │   │   │   ├── 0010.wav
    │   │   │   │   │   │   ├── 0011.wav
    │   │   │   │   │   │   ├── 0012.wav
    │   │   │   │   │   │   ├── 0013.wav
    │   │   │   │   │   │   ├── 0014.wav
    │   │   │   │   │   │   ├── 0015.wav
    │   │   │   │   │   │   ├── 0016.wav
    │   │   │   │   │   │   ├── 0017.wav
    │   │   │   │   │   │   ├── 0018.wav
    │   │   │   │   │   │   ├── 0019.wav
    │   │   │   │   │   │   ├── 0020.wav
    │   │   │   │   │   │   ├── 0021.wav
    │   │   │   │   │   │   ├── 0022.wav
    │   │   │   │   │   │   ├── 0023.wav
    │   │   │   │   │   │   ├── 0024.wav
    │   │   │   │   │   │   ├── 0025.wav
    │   │   │   │   │   │   ├── 0026.wav
    │   │   │   │   │   │   ├── 0027.wav
    │   │   │   │   │   │   ├── 0028.wav
    │   │   │   │   │   │   ├── 0029.wav
    │   │   │   │   │   │   ├── 0030.wav
    │   │   │   │   │   │   ├── 0031.wav
    │   │   │   │   │   │   ├── 0032.wav
    │   │   │   │   │   │   ├── 0033.wav
    │   │   │   │   │   │   ├── 0034.wav
    │   │   │   │   │   │   ├── 0035.wav
    │   │   │   │   │   │   ├── 0036.wav
    │   │   │   │   │   │   ├── 0037.wav
    │   │   │   │   │   │   ├── 0038.wav
    │   │   │   │   │   │   ├── 0039.wav
    │   │   │   │   │   │   └── 0040.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut3_setup
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   ├── 0005.wav
    │   │   │   │   │   │   ├── 0006.wav
    │   │   │   │   │   │   ├── 0007.wav
    │   │   │   │   │   │   ├── 0008.wav
    │   │   │   │   │   │   ├── 0009.wav
    │   │   │   │   │   │   ├── 0010.wav
    │   │   │   │   │   │   ├── 0011.wav
    │   │   │   │   │   │   ├── 0012.wav
    │   │   │   │   │   │   ├── 0013.wav
    │   │   │   │   │   │   ├── 0014.wav
    │   │   │   │   │   │   ├── 0015.wav
    │   │   │   │   │   │   ├── 0016.wav
    │   │   │   │   │   │   ├── 0017.wav
    │   │   │   │   │   │   ├── 0018.wav
    │   │   │   │   │   │   ├── 0019.wav
    │   │   │   │   │   │   ├── 0020.wav
    │   │   │   │   │   │   ├── 0021.wav
    │   │   │   │   │   │   ├── 0022.wav
    │   │   │   │   │   │   ├── 0023.wav
    │   │   │   │   │   │   ├── 0024.wav
    │   │   │   │   │   │   ├── 0025.wav
    │   │   │   │   │   │   ├── 0026.wav
    │   │   │   │   │   │   ├── 0027.wav
    │   │   │   │   │   │   ├── 0028.wav
    │   │   │   │   │   │   ├── 0029.wav
    │   │   │   │   │   │   ├── 0030.wav
    │   │   │   │   │   │   ├── 0031.wav
    │   │   │   │   │   │   ├── 0032.wav
    │   │   │   │   │   │   ├── 0033.wav
    │   │   │   │   │   │   ├── 0034.wav
    │   │   │   │   │   │   ├── 0035.wav
    │   │   │   │   │   │   ├── 0036.wav
    │   │   │   │   │   │   ├── 0037.wav
    │   │   │   │   │   │   ├── 0038.wav
    │   │   │   │   │   │   ├── 0039.wav
    │   │   │   │   │   │   └── 0040.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut3_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── room_edit_meta.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── cut4_setup
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   ├── 0005.wav
    │   │   │   │   │   │   ├── 0006.wav
    │   │   │   │   │   │   ├── 0007.wav
    │   │   │   │   │   │   ├── 0008.wav
    │   │   │   │   │   │   ├── 0009.wav
    │   │   │   │   │   │   ├── 0010.wav
    │   │   │   │   │   │   ├── 0011.wav
    │   │   │   │   │   │   ├── 0012.wav
    │   │   │   │   │   │   ├── 0013.wav
    │   │   │   │   │   │   ├── 0014.wav
    │   │   │   │   │   │   ├── 0015.wav
    │   │   │   │   │   │   ├── 0016.wav
    │   │   │   │   │   │   ├── 0017.wav
    │   │   │   │   │   │   ├── 0018.wav
    │   │   │   │   │   │   ├── 0019.wav
    │   │   │   │   │   │   ├── 0020.wav
    │   │   │   │   │   │   ├── 0021.wav
    │   │   │   │   │   │   ├── 0022.wav
    │   │   │   │   │   │   ├── 0023.wav
    │   │   │   │   │   │   ├── 0024.wav
    │   │   │   │   │   │   ├── 0025.wav
    │   │   │   │   │   │   ├── 0026.wav
    │   │   │   │   │   │   ├── 0027.wav
    │   │   │   │   │   │   ├── 0028.wav
    │   │   │   │   │   │   ├── 0029.wav
    │   │   │   │   │   │   ├── 0030.wav
    │   │   │   │   │   │   ├── 0031.wav
    │   │   │   │   │   │   ├── 0032.wav
    │   │   │   │   │   │   ├── 0033.wav
    │   │   │   │   │   │   ├── 0034.wav
    │   │   │   │   │   │   ├── 0035.wav
    │   │   │   │   │   │   ├── 0036.wav
    │   │   │   │   │   │   ├── 0037.wav
    │   │   │   │   │   │   ├── 0038.wav
    │   │   │   │   │   │   ├── 0039.wav
    │   │   │   │   │   │   └── 0040.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut4_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── floor_edits.txt
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── door58_frames
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── door59_frames
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── door59_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── door60_frames
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── door61_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── egypt_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   ├── overwrite_0000.png
    │   │   │   │   │   │   ├── overwrite_0001.png
    │   │   │   │   │   │   ├── overwrite_0002.png
    │   │   │   │   │   │   └── overwrite_0003.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── room_edits.txt
    │   │   │   │   │   └── texture_edits.txt
    │   │   │   │   ├── explosion
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── floor_data_fixes
    │   │   │   │   │   ├── atlantis.txt
    │   │   │   │   │   ├── cat.txt
    │   │   │   │   │   ├── caves.txt
    │   │   │   │   │   ├── cistern.txt
    │   │   │   │   │   ├── colosseum.txt
    │   │   │   │   │   ├── egypt.txt
    │   │   │   │   │   ├── folly.txt
    │   │   │   │   │   ├── hive.txt
    │   │   │   │   │   ├── khamoon.txt
    │   │   │   │   │   ├── mines.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── obelisk.txt
    │   │   │   │   │   ├── pyramid.txt
    │   │   │   │   │   ├── qualopec.txt
    │   │   │   │   │   ├── sanctuary.txt
    │   │   │   │   │   ├── stronghold.txt
    │   │   │   │   │   ├── tihocan.txt
    │   │   │   │   │   └── valley.txt
    │   │   │   │   ├── folly_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── font
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── gun_glow
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── inv_background
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── item_rotation_fixes
    │   │   │   │   │   ├── atlantis.txt
    │   │   │   │   │   ├── cat.txt
    │   │   │   │   │   ├── caves.txt
    │   │   │   │   │   ├── cistern.txt
    │   │   │   │   │   ├── colosseum.txt
    │   │   │   │   │   ├── egypt.txt
    │   │   │   │   │   ├── folly.txt
    │   │   │   │   │   ├── hive.txt
    │   │   │   │   │   ├── khamoon.txt
    │   │   │   │   │   ├── midas.txt
    │   │   │   │   │   ├── mines.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── obelisk.txt
    │   │   │   │   │   ├── pyramid.txt
    │   │   │   │   │   ├── qualopec.txt
    │   │   │   │   │   ├── sanctuary.txt
    │   │   │   │   │   ├── stronghold.txt
    │   │   │   │   │   ├── tihocan.txt
    │   │   │   │   │   ├── valley.txt
    │   │   │   │   │   └── vilcabamba.txt
    │   │   │   │   ├── item_sprites
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── khamoon_mummy
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── khamoon_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   ├── overwrite_0000.png
    │   │   │   │   │   │   ├── overwrite_0001.png
    │   │   │   │   │   │   ├── overwrite_0002.png
    │   │   │   │   │   │   └── overwrite_0003.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── room_edits.txt
    │   │   │   │   │   └── texture_edits.txt
    │   │   │   │   ├── lara_animations
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   ├── 0005.wav
    │   │   │   │   │   │   ├── 0006.wav
    │   │   │   │   │   │   └── 0007.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_extra
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_feet_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   └── 0004.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_guns
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   ├── 0005.wav
    │   │   │   │   │   │   ├── 0006.wav
    │   │   │   │   │   │   ├── 0007.wav
    │   │   │   │   │   │   ├── 0008.wav
    │   │   │   │   │   │   ├── 0009.wav
    │   │   │   │   │   │   ├── 0010.wav
    │   │   │   │   │   │   ├── 0011.wav
    │   │   │   │   │   │   ├── 0012.wav
    │   │   │   │   │   │   ├── 0013.wav
    │   │   │   │   │   │   ├── 0014.wav
    │   │   │   │   │   │   ├── 0015.wav
    │   │   │   │   │   │   └── 0016.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_gym_guns
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   ├── 0005.wav
    │   │   │   │   │   │   ├── 0006.wav
    │   │   │   │   │   │   ├── 0007.wav
    │   │   │   │   │   │   ├── 0008.wav
    │   │   │   │   │   │   ├── 0009.wav
    │   │   │   │   │   │   ├── 0010.wav
    │   │   │   │   │   │   ├── 0011.wav
    │   │   │   │   │   │   ├── 0012.wav
    │   │   │   │   │   │   ├── 0013.wav
    │   │   │   │   │   │   ├── 0014.wav
    │   │   │   │   │   │   ├── 0015.wav
    │   │   │   │   │   │   ├── 0016.wav
    │   │   │   │   │   │   ├── 0017.wav
    │   │   │   │   │   │   ├── 0018.wav
    │   │   │   │   │   │   ├── 0019.wav
    │   │   │   │   │   │   └── 0020.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_outfits
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   └── 0004.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── meshfixes
    │   │   │   │   │   ├── cat.txt
    │   │   │   │   │   ├── egypt.txt
    │   │   │   │   │   ├── khamoon.txt
    │   │   │   │   │   ├── mines.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── obelisk.txt
    │   │   │   │   │   └── sanctuary.txt
    │   │   │   │   ├── mines_door_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   └── 0001.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── mines_pushblocks
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── misc_sprites
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── obelisk_skybox
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── panther_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── pda_model
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── photo
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── pickup_aid
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── ps1_blend
    │   │   │   │   │   ├── atlantis.txt
    │   │   │   │   │   ├── cistern.txt
    │   │   │   │   │   ├── colosseum.txt
    │   │   │   │   │   ├── cut1.txt
    │   │   │   │   │   ├── cut3.txt
    │   │   │   │   │   ├── cut4.txt
    │   │   │   │   │   ├── folly.txt
    │   │   │   │   │   ├── gym.txt
    │   │   │   │   │   ├── khamoon.txt
    │   │   │   │   │   ├── midas.txt
    │   │   │   │   │   ├── mines.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── obelisk.txt
    │   │   │   │   │   ├── pyramid.txt
    │   │   │   │   │   ├── qualopec.txt
    │   │   │   │   │   ├── sanctuary.txt
    │   │   │   │   │   ├── tihocan.txt
    │   │   │   │   │   ├── valley.txt
    │   │   │   │   │   └── vilcabamba.txt
    │   │   │   │   ├── qualopec_door_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── qualopec_textures
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   └── 0001.wav
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   ├── overwrite_0000.png
    │   │   │   │   │   │   └── overwrite_0001.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── sanctuary_scion
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── scion_alignment
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── scion_collision
    │   │   │   │   │   ├── frame_replace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── shimmy_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   └── 0001.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── skate_kid_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── sparks_gfx
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── sprite_alignment
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── texture_fixes
    │   │   │   │   │   ├── caves
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       ├── overwrite_0001.png
    │   │   │   │   │   │       └── overwrite_0002.png
    │   │   │   │   │   ├── cistern
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       └── overwrite_0001.png
    │   │   │   │   │   ├── colosseum
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       └── overwrite_0001.png
    │   │   │   │   │   ├── folly
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       └── overwrite_0001.png
    │   │   │   │   │   ├── gym
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       └── overwrite_0000.png
    │   │   │   │   │   ├── hive
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       └── overwrite_0001.png
    │   │   │   │   │   ├── midas
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       ├── overwrite_0001.png
    │   │   │   │   │   │       ├── overwrite_0002.png
    │   │   │   │   │   │       ├── overwrite_0003.png
    │   │   │   │   │   │       ├── overwrite_0004.png
    │   │   │   │   │   │       ├── overwrite_0005.png
    │   │   │   │   │   │       ├── overwrite_0006.png
    │   │   │   │   │   │       └── overwrite_0007.png
    │   │   │   │   │   ├── mines
    │   │   │   │   │   │   ├── textures
    │   │   │   │   │   │   │   ├── overwrite_0000.png
    │   │   │   │   │   │   │   └── overwrite_0001.png
    │   │   │   │   │   │   └── palette.bin
    │   │   │   │   │   ├── obelisk
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       ├── overwrite_0001.png
    │   │   │   │   │   │       ├── overwrite_0002.png
    │   │   │   │   │   │       ├── overwrite_0003.png
    │   │   │   │   │   │       └── overwrite_0004.png
    │   │   │   │   │   ├── pyramid
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       └── overwrite_0001.png
    │   │   │   │   │   ├── sanctuary
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       └── overwrite_0001.png
    │   │   │   │   │   ├── stronghold
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       └── overwrite_0001.png
    │   │   │   │   │   ├── tihocan
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       └── overwrite_0001.png
    │   │   │   │   │   ├── title
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       └── overwrite_0000.png
    │   │   │   │   │   ├── valley
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       ├── overwrite_0000.png
    │   │   │   │   │   │       └── overwrite_0001.png
    │   │   │   │   │   ├── caves.txt
    │   │   │   │   │   ├── cistern.txt
    │   │   │   │   │   ├── colosseum.txt
    │   │   │   │   │   ├── cut1.txt
    │   │   │   │   │   ├── folly.txt
    │   │   │   │   │   ├── gym.txt
    │   │   │   │   │   ├── hive.txt
    │   │   │   │   │   ├── midas.txt
    │   │   │   │   │   ├── mines.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── obelisk.txt
    │   │   │   │   │   ├── pyramid.txt
    │   │   │   │   │   ├── sanctuary.txt
    │   │   │   │   │   ├── stronghold.txt
    │   │   │   │   │   ├── tihocan.txt
    │   │   │   │   │   ├── title.txt
    │   │   │   │   │   └── valley.txt
    │   │   │   │   ├── tihocan_skybox
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── uw_switch_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── uzi_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── valley_skybox
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── floor_edits.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── vilcabamba_door_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── vilcabamba_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   ├── overwrite_0000.png
    │   │   │   │   │   │   ├── overwrite_0001.png
    │   │   │   │   │   │   └── overwrite_0002.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── room_edit_meta.txt
    │   │   │   │   │   ├── room_edits.txt
    │   │   │   │   │   └── texture_edits.txt
    │   │   │   │   ├── wall_switch_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   └── winston_model
    │   │   │   │       ├── samples
    │   │   │   │       │   ├── 0000.wav
    │   │   │   │       │   ├── 0001.wav
    │   │   │   │       │   ├── 0002.wav
    │   │   │   │       │   ├── 0003.wav
    │   │   │   │       │   ├── 0004.wav
    │   │   │   │       │   ├── 0005.wav
    │   │   │   │       │   ├── 0006.wav
    │   │   │   │       │   ├── 0007.wav
    │   │   │   │       │   ├── 0008.wav
    │   │   │   │       │   ├── 0009.wav
    │   │   │   │       │   ├── 0010.wav
    │   │   │   │       │   ├── 0011.wav
    │   │   │   │       │   ├── 0012.wav
    │   │   │   │       │   ├── 0013.wav
    │   │   │   │       │   └── 0014.wav
    │   │   │   │       ├── content.wad2
    │   │   │   │       └── mod.txt
    │   │   │   ├── levels
    │   │   │   │   ├── cut1.phd
    │   │   │   │   ├── cut2.phd
    │   │   │   │   ├── cut3.phd
    │   │   │   │   ├── cut4.phd
    │   │   │   │   ├── gym.phd
    │   │   │   │   ├── level1.phd
    │   │   │   │   ├── level2.phd
    │   │   │   │   ├── level3a.phd
    │   │   │   │   ├── level3b.phd
    │   │   │   │   ├── level4.phd
    │   │   │   │   ├── level5.phd
    │   │   │   │   ├── level6.phd
    │   │   │   │   ├── level7a.phd
    │   │   │   │   ├── level7b.phd
    │   │   │   │   ├── level8a.phd
    │   │   │   │   ├── level8b.phd
    │   │   │   │   ├── level8c.phd
    │   │   │   │   ├── level10a.phd
    │   │   │   │   ├── level10b.phd
    │   │   │   │   ├── level10c.phd
    │   │   │   │   └── title.phd
    │   │   │   ├── music
    │   │   │   │   ├── track02.flac
    │   │   │   │   ├── track03.flac
    │   │   │   │   ├── track04.flac
    │   │   │   │   ├── track05.flac
    │   │   │   │   ├── track06.flac
    │   │   │   │   ├── track07.flac
    │   │   │   │   ├── track08.flac
    │   │   │   │   ├── track09.flac
    │   │   │   │   ├── track10.flac
    │   │   │   │   ├── track11.flac
    │   │   │   │   ├── track12.flac
    │   │   │   │   ├── track13.flac
    │   │   │   │   ├── track14.flac
    │   │   │   │   ├── track15.flac
    │   │   │   │   ├── track16.flac
    │   │   │   │   ├── track17.flac
    │   │   │   │   ├── track18.flac
    │   │   │   │   ├── track19.flac
    │   │   │   │   ├── track20.flac
    │   │   │   │   ├── track21.flac
    │   │   │   │   ├── track22.flac
    │   │   │   │   ├── track23.flac
    │   │   │   │   ├── track24.flac
    │   │   │   │   ├── track25.flac
    │   │   │   │   ├── track26.flac
    │   │   │   │   ├── track27.flac
    │   │   │   │   ├── track28.flac
    │   │   │   │   ├── track29.flac
    │   │   │   │   ├── track30.flac
    │   │   │   │   ├── track31.flac
    │   │   │   │   ├── track32.flac
    │   │   │   │   ├── track33.flac
    │   │   │   │   ├── track34.flac
    │   │   │   │   ├── track35.flac
    │   │   │   │   ├── track36.flac
    │   │   │   │   ├── track37.flac
    │   │   │   │   ├── track38.flac
    │   │   │   │   ├── track39.flac
    │   │   │   │   ├── track40.flac
    │   │   │   │   ├── track41.flac
    │   │   │   │   ├── track42.flac
    │   │   │   │   ├── track43.flac
    │   │   │   │   ├── track44.flac
    │   │   │   │   ├── track45.flac
    │   │   │   │   ├── track46.flac
    │   │   │   │   ├── track47.flac
    │   │   │   │   ├── track48.flac
    │   │   │   │   ├── track49.flac
    │   │   │   │   ├── track50.flac
    │   │   │   │   ├── track51.flac
    │   │   │   │   ├── track52.flac
    │   │   │   │   ├── track53.flac
    │   │   │   │   ├── track54.flac
    │   │   │   │   ├── track55.flac
    │   │   │   │   ├── track56.flac
    │   │   │   │   ├── track57.flac
    │   │   │   │   ├── track58.flac
    │   │   │   │   ├── track59.flac
    │   │   │   │   └── track60.flac
    │   │   │   ├── scripts
    │   │   │   │   ├── _game.lua
    │   │   │   │   ├── gym.lua
    │   │   │   │   ├── level3b.lua
    │   │   │   │   ├── level8c.lua
    │   │   │   │   └── level10b.lua
    │   │   │   ├── catalog_item_actions.csv
    │   │   │   ├── catalog_lara_anims.csv
    │   │   │   ├── catalog_lara_states.csv
    │   │   │   ├── catalog_music.csv
    │   │   │   ├── catalog_objects.csv
    │   │   │   ├── catalog_samples.csv
    │   │   │   ├── gameflow.json5
    │   │   │   ├── inv_ring.json5
    │   │   │   ├── strings-de.json5
    │   │   │   ├── strings-en-gb.json5
    │   │   │   ├── strings-es.json5
    │   │   │   ├── strings-fr.json5
    │   │   │   ├── strings-gd.json5
    │   │   │   ├── strings-it.json5
    │   │   │   ├── strings-pl.json5
    │   │   │   ├── strings-ru.json5
    │   │   │   ├── strings-uk.json5
    │   │   │   ├── strings.json5
    │   │   │   └── weapons.json5
    │   │   ├── tr1-demo-pc
    │   │   │   ├── gameflow.json5
    │   │   │   ├── strings-de.json5
    │   │   │   ├── strings-es.json5
    │   │   │   ├── strings-fr.json5
    │   │   │   ├── strings-gd.json5
    │   │   │   ├── strings-it.json5
    │   │   │   ├── strings-pl.json5
    │   │   │   ├── strings-ru.json5
    │   │   │   ├── strings-uk.json5
    │   │   │   └── strings.json5
    │   │   ├── tr1-level
    │   │   │   ├── gameflow.json5
    │   │   │   ├── strings-de.json5
    │   │   │   ├── strings-es.json5
    │   │   │   ├── strings-fr.json5
    │   │   │   ├── strings-gd.json5
    │   │   │   ├── strings-it.json5
    │   │   │   ├── strings-pl.json5
    │   │   │   ├── strings-ru.json5
    │   │   │   ├── strings-uk.json5
    │   │   │   └── strings.json5
    │   │   ├── tr1-ub
    │   │   │   ├── images
    │   │   │   │   ├── og
    │   │   │   │   │   └── pc
    │   │   │   │   │       ├── credits_ub.webp
    │   │   │   │   │       └── title_ub.webp
    │   │   │   │   ├── credits_ub.webp
    │   │   │   │   ├── title_ub.webp
    │   │   │   │   ├── ub_loading1.webp
    │   │   │   │   └── ub_loading2.webp
    │   │   │   ├── levels
    │   │   │   │   ├── cat.phd
    │   │   │   │   ├── egypt.phd
    │   │   │   │   ├── end2.phd
    │   │   │   │   └── end.phd
    │   │   │   ├── scripts
    │   │   │   │   └── _game.lua
    │   │   │   ├── gameflow.json5
    │   │   │   ├── strings-de.json5
    │   │   │   ├── strings-es.json5
    │   │   │   ├── strings-fr.json5
    │   │   │   ├── strings-gd.json5
    │   │   │   ├── strings-it.json5
    │   │   │   ├── strings-pl.json5
    │   │   │   ├── strings-ru.json5
    │   │   │   ├── strings-uk.json5
    │   │   │   └── strings.json5
    │   │   ├── tr2
    │   │   │   ├── fmv
    │   │   │   │   ├── ancient.rpl
    │   │   │   │   ├── crash.rpl
    │   │   │   │   ├── end.rpl
    │   │   │   │   ├── jeep.rpl
    │   │   │   │   ├── landing.rpl
    │   │   │   │   ├── logo.rpl
    │   │   │   │   ├── modern.rpl
    │   │   │   │   └── ms.rpl
    │   │   │   ├── images
    │   │   │   │   ├── 3x2
    │   │   │   │   │   ├── china.webp
    │   │   │   │   │   ├── credit01.webp
    │   │   │   │   │   ├── credit02.webp
    │   │   │   │   │   ├── credit03.webp
    │   │   │   │   │   ├── credit04.webp
    │   │   │   │   │   ├── credit05.webp
    │   │   │   │   │   ├── credit06.webp
    │   │   │   │   │   ├── credit07.webp
    │   │   │   │   │   ├── credit08.webp
    │   │   │   │   │   ├── end.webp
    │   │   │   │   │   ├── legal_eu.webp
    │   │   │   │   │   ├── legal_us.webp
    │   │   │   │   │   ├── mansion.webp
    │   │   │   │   │   ├── rig.webp
    │   │   │   │   │   ├── tibet.webp
    │   │   │   │   │   ├── titan.webp
    │   │   │   │   │   ├── title_eu.webp
    │   │   │   │   │   ├── title_us.webp
    │   │   │   │   │   └── venice.webp
    │   │   │   │   ├── 4x3
    │   │   │   │   │   ├── china.webp
    │   │   │   │   │   ├── credit01.webp
    │   │   │   │   │   ├── credit02.webp
    │   │   │   │   │   ├── credit03.webp
    │   │   │   │   │   ├── credit04.webp
    │   │   │   │   │   ├── credit05.webp
    │   │   │   │   │   ├── credit06.webp
    │   │   │   │   │   ├── credit07.webp
    │   │   │   │   │   ├── credit08.webp
    │   │   │   │   │   ├── end.webp
    │   │   │   │   │   ├── legal_eu.webp
    │   │   │   │   │   ├── legal_us.webp
    │   │   │   │   │   ├── mansion.webp
    │   │   │   │   │   ├── rig.webp
    │   │   │   │   │   ├── tibet.webp
    │   │   │   │   │   ├── titan.webp
    │   │   │   │   │   ├── title_eu.webp
    │   │   │   │   │   ├── title_us.webp
    │   │   │   │   │   └── venice.webp
    │   │   │   │   ├── og
    │   │   │   │   │   └── pc
    │   │   │   │   │       ├── china.webp
    │   │   │   │   │       ├── credit01.webp
    │   │   │   │   │       ├── credit02.webp
    │   │   │   │   │       ├── credit03.webp
    │   │   │   │   │       ├── credit04.webp
    │   │   │   │   │       ├── credit05.webp
    │   │   │   │   │       ├── credit06.webp
    │   │   │   │   │       ├── credit07.webp
    │   │   │   │   │       ├── credit08.webp
    │   │   │   │   │       ├── end.webp
    │   │   │   │   │       ├── legal.webp
    │   │   │   │   │       ├── mansion.webp
    │   │   │   │   │       ├── rig.webp
    │   │   │   │   │       ├── tibet.webp
    │   │   │   │   │       ├── titan.webp
    │   │   │   │   │       ├── title_eu.webp
    │   │   │   │   │       ├── title_us.webp
    │   │   │   │   │       └── venice.webp
    │   │   │   │   ├── china.webp
    │   │   │   │   ├── credit01.webp
    │   │   │   │   ├── credit02.webp
    │   │   │   │   ├── credit03.webp
    │   │   │   │   ├── credit04.webp
    │   │   │   │   ├── credit05.webp
    │   │   │   │   ├── credit06.webp
    │   │   │   │   ├── credit07.webp
    │   │   │   │   ├── credit08.webp
    │   │   │   │   ├── end.webp
    │   │   │   │   ├── legal_eu.webp
    │   │   │   │   ├── legal_us.webp
    │   │   │   │   ├── mansion.webp
    │   │   │   │   ├── rig.webp
    │   │   │   │   ├── tibet.webp
    │   │   │   │   ├── titan.webp
    │   │   │   │   ├── title_eu.webp
    │   │   │   │   ├── title_us.webp
    │   │   │   │   └── venice.webp
    │   │   │   ├── injections
    │   │   │   │   ├── barkhang_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── barkhang_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── barkhang_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── bartoli_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   └── overwrite_0000.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── binoculars
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── boat_bits
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── boat_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── breakable_tile_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   └── 0002.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cameras
    │   │   │   │   │   ├── barkhang.txt
    │   │   │   │   │   ├── deck.txt
    │   │   │   │   │   ├── diving.txt
    │   │   │   │   │   ├── kingdom.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── wall.txt
    │   │   │   │   │   └── wreck.txt
    │   │   │   │   ├── coldwar_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── common_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── common_pickup_meshes_gm
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── controls_models
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── crystal
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── crystals
    │   │   │   │   │   ├── barkhang.txt
    │   │   │   │   │   ├── bartoli.txt
    │   │   │   │   │   ├── catacombs.txt
    │   │   │   │   │   ├── coldwar.txt
    │   │   │   │   │   ├── deck.txt
    │   │   │   │   │   ├── diving.txt
    │   │   │   │   │   ├── fathoms.txt
    │   │   │   │   │   ├── floating.txt
    │   │   │   │   │   ├── fools.txt
    │   │   │   │   │   ├── furnace.txt
    │   │   │   │   │   ├── kingdom.txt
    │   │   │   │   │   ├── lair.txt
    │   │   │   │   │   ├── living.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── opera.txt
    │   │   │   │   │   ├── palace.txt
    │   │   │   │   │   ├── rig.txt
    │   │   │   │   │   ├── tibet.txt
    │   │   │   │   │   ├── vegas.txt
    │   │   │   │   │   ├── venice.txt
    │   │   │   │   │   ├── wall.txt
    │   │   │   │   │   ├── wreck.txt
    │   │   │   │   │   └── xian.txt
    │   │   │   │   ├── cut2_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut3_gunflash
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut3_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut3_textures
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   └── 0003.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── cut4_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut4_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── dagger_sprite
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── deck_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── deck_plants
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── detonator_lights
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── diving_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── diving_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   └── 0002.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── diving_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── room_edit_meta.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── door106_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── door107_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── door108_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── door110_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── door111_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── explosion
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── fathoms_goon_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   ├── 0005.wav
    │   │   │   │   │   │   ├── 0006.wav
    │   │   │   │   │   │   ├── 0007.wav
    │   │   │   │   │   │   ├── 0008.wav
    │   │   │   │   │   │   ├── 0009.wav
    │   │   │   │   │   │   ├── 0010.wav
    │   │   │   │   │   │   ├── 0011.wav
    │   │   │   │   │   │   └── 0012.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── fathoms_plants
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── floating_item_sprites
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── floating_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── floating_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── floor_edits.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── room_edit_meta.txt
    │   │   │   │   │   ├── room_edits.txt
    │   │   │   │   │   └── vis_portal_edits.txt
    │   │   │   │   ├── floor_data_fixes
    │   │   │   │   │   ├── barkhang.txt
    │   │   │   │   │   ├── catacombs.txt
    │   │   │   │   │   ├── coldwar.txt
    │   │   │   │   │   ├── deck.txt
    │   │   │   │   │   ├── floating.txt
    │   │   │   │   │   ├── gym.txt
    │   │   │   │   │   ├── living.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── opera.txt
    │   │   │   │   │   ├── palace.txt
    │   │   │   │   │   ├── tibet.txt
    │   │   │   │   │   ├── vegas.txt
    │   │   │   │   │   ├── venice.txt
    │   │   │   │   │   ├── wreck.txt
    │   │   │   │   │   └── xian.txt
    │   │   │   │   ├── font
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── fools_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── furnace_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── guardian_death_commands
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── gym_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   └── 0002.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── gym_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   ├── overwrite_0000.png
    │   │   │   │   │   │   └── overwrite_0001.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── house_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   └── 0004.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── house_shower_frames
    │   │   │   │   │   ├── cinematic_frames.bin
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── house_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   ├── overwrite_0000.png
    │   │   │   │   │   │   └── overwrite_0001.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── inv_background
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── item_rotation_fixes
    │   │   │   │   │   ├── barkhang.txt
    │   │   │   │   │   ├── catacombs.txt
    │   │   │   │   │   ├── coldwar.txt
    │   │   │   │   │   ├── deck.txt
    │   │   │   │   │   ├── diving.txt
    │   │   │   │   │   ├── fathoms.txt
    │   │   │   │   │   ├── floating.txt
    │   │   │   │   │   ├── fools.txt
    │   │   │   │   │   ├── furnace.txt
    │   │   │   │   │   ├── house.txt
    │   │   │   │   │   ├── kingdom.txt
    │   │   │   │   │   ├── living.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── opera.txt
    │   │   │   │   │   ├── palace.txt
    │   │   │   │   │   ├── rig.txt
    │   │   │   │   │   ├── tibet.txt
    │   │   │   │   │   ├── vegas.txt
    │   │   │   │   │   ├── venice.txt
    │   │   │   │   │   ├── wall.txt
    │   │   │   │   │   ├── wreck.txt
    │   │   │   │   │   └── xian.txt
    │   │   │   │   ├── lair_bartolipos
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lair_item_sprites
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_animations
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   └── 0002.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_extra
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_guns
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   └── 0004.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_gym_guns
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   └── 0005.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_house_guns
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   └── 0004.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_outfits
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   └── 0004.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_rifle_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_vegas_guns
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   └── 0004.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── living_deck_goon_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   └── 0002.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── living_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── living_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   └── 0001.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── loose_boards_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── misc_sprites
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── music_tracks
    │   │   │   │   │   ├── barkhang.txt
    │   │   │   │   │   ├── bartoli.txt
    │   │   │   │   │   ├── catacombs.txt
    │   │   │   │   │   ├── coldwar.txt
    │   │   │   │   │   ├── deck.txt
    │   │   │   │   │   ├── diving.txt
    │   │   │   │   │   ├── fathoms.txt
    │   │   │   │   │   ├── floating.txt
    │   │   │   │   │   ├── fools.txt
    │   │   │   │   │   ├── furnace.txt
    │   │   │   │   │   ├── gym.txt
    │   │   │   │   │   ├── house.txt
    │   │   │   │   │   ├── kingdom.txt
    │   │   │   │   │   ├── lair.txt
    │   │   │   │   │   ├── living.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── opera.txt
    │   │   │   │   │   ├── palace.txt
    │   │   │   │   │   ├── rig.txt
    │   │   │   │   │   ├── tibet.txt
    │   │   │   │   │   ├── vegas.txt
    │   │   │   │   │   ├── venice.txt
    │   │   │   │   │   ├── wall.txt
    │   │   │   │   │   ├── wreck.txt
    │   │   │   │   │   └── xian.txt
    │   │   │   │   ├── objects
    │   │   │   │   │   ├── coldwar.txt
    │   │   │   │   │   ├── furnace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── opera_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   └── 0001.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── opera_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── pda_model
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── photo
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── pickup_aid
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── portcullis_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   └── 0001.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── ps1_blend
    │   │   │   │   │   ├── barkhang.txt
    │   │   │   │   │   ├── bartoli.txt
    │   │   │   │   │   ├── catacombs.txt
    │   │   │   │   │   ├── cut3.txt
    │   │   │   │   │   ├── deck.txt
    │   │   │   │   │   ├── diving.txt
    │   │   │   │   │   ├── fathoms.txt
    │   │   │   │   │   ├── floating.txt
    │   │   │   │   │   ├── gym.txt
    │   │   │   │   │   ├── house.txt
    │   │   │   │   │   ├── lair.txt
    │   │   │   │   │   ├── living.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── opera.txt
    │   │   │   │   │   ├── palace.txt
    │   │   │   │   │   ├── rig.txt
    │   │   │   │   │   ├── tibet.txt
    │   │   │   │   │   ├── title.txt
    │   │   │   │   │   ├── venice.txt
    │   │   │   │   │   ├── wall.txt
    │   │   │   │   │   ├── wreck.txt
    │   │   │   │   │   └── xian.txt
    │   │   │   │   ├── rig_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── rig_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   └── overwrite_0000.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── room_edit_meta.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── scuba_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── seaweed_collision
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── secret_fd
    │   │   │   │   │   ├── bartoli.txt
    │   │   │   │   │   ├── deck.txt
    │   │   │   │   │   ├── fathoms.txt
    │   │   │   │   │   ├── living.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── palace.txt
    │   │   │   │   │   └── wreck.txt
    │   │   │   │   ├── secret_models_gm
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── secret_models_og
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── shark_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── sparks_gfx
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── texture_fixes
    │   │   │   │   │   ├── furnace
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       └── overwrite_0000.png
    │   │   │   │   │   ├── wreck
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       └── overwrite_0000.png
    │   │   │   │   │   ├── catacombs.txt
    │   │   │   │   │   ├── cut2.txt
    │   │   │   │   │   ├── deck.txt
    │   │   │   │   │   ├── fathoms.txt
    │   │   │   │   │   ├── fools.txt
    │   │   │   │   │   ├── furnace.txt
    │   │   │   │   │   ├── kingdom.txt
    │   │   │   │   │   ├── lair.txt
    │   │   │   │   │   ├── living.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── palace.txt
    │   │   │   │   │   ├── title.txt
    │   │   │   │   │   ├── wall.txt
    │   │   │   │   │   └── wreck.txt
    │   │   │   │   ├── tibet_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── vegas_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   ├── overwrite_0000.png
    │   │   │   │   │   │   └── overwrite_0001.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── venice_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   └── overwrite_0000.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── wall_switch_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── winston_model
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   ├── 0005.wav
    │   │   │   │   │   │   ├── 0006.wav
    │   │   │   │   │   │   ├── 0007.wav
    │   │   │   │   │   │   ├── 0008.wav
    │   │   │   │   │   │   ├── 0009.wav
    │   │   │   │   │   │   ├── 0010.wav
    │   │   │   │   │   │   ├── 0011.wav
    │   │   │   │   │   │   ├── 0012.wav
    │   │   │   │   │   │   ├── 0013.wav
    │   │   │   │   │   │   └── 0014.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── wreck_goon_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── wreck_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── wreck_plants
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── xian_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── xian_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   └── xian_textures
    │   │   │   │       ├── content.wad2
    │   │   │   │       ├── frames.txt
    │   │   │   │       ├── mesh_edits.txt
    │   │   │   │       ├── mod.txt
    │   │   │   │       ├── room_edit_meta.txt
    │   │   │   │       └── room_edits.txt
    │   │   │   ├── levels
    │   │   │   │   ├── assault.tr2
    │   │   │   │   ├── boat.tr2
    │   │   │   │   ├── catacomb.tr2
    │   │   │   │   ├── cut1.tr2
    │   │   │   │   ├── cut2.tr2
    │   │   │   │   ├── cut3.tr2
    │   │   │   │   ├── cut4.tr2
    │   │   │   │   ├── deck.tr2
    │   │   │   │   ├── emprtomb.tr2
    │   │   │   │   ├── floating.tr2
    │   │   │   │   ├── house.tr2
    │   │   │   │   ├── icecave.tr2
    │   │   │   │   ├── keel.tr2
    │   │   │   │   ├── living.tr2
    │   │   │   │   ├── monastry.tr2
    │   │   │   │   ├── opera.tr2
    │   │   │   │   ├── platform.tr2
    │   │   │   │   ├── rig.tr2
    │   │   │   │   ├── skidoo.tr2
    │   │   │   │   ├── title.tr2
    │   │   │   │   ├── unwater.tr2
    │   │   │   │   ├── venice.tr2
    │   │   │   │   ├── wall.tr2
    │   │   │   │   └── xian.tr2
    │   │   │   ├── music
    │   │   │   │   ├── 2.mp3
    │   │   │   │   ├── 3.mp3
    │   │   │   │   ├── 4.mp3
    │   │   │   │   ├── 5.mp3
    │   │   │   │   ├── 6.mp3
    │   │   │   │   ├── 7.mp3
    │   │   │   │   ├── 8.mp3
    │   │   │   │   ├── 9.mp3
    │   │   │   │   ├── 10.mp3
    │   │   │   │   ├── 11.mp3
    │   │   │   │   ├── 12.mp3
    │   │   │   │   ├── 13.mp3
    │   │   │   │   ├── 14.mp3
    │   │   │   │   ├── 15.mp3
    │   │   │   │   ├── 16.mp3
    │   │   │   │   ├── 17.mp3
    │   │   │   │   ├── 18.mp3
    │   │   │   │   ├── 19.mp3
    │   │   │   │   ├── 20.mp3
    │   │   │   │   ├── 21.mp3
    │   │   │   │   ├── 22.mp3
    │   │   │   │   ├── 23.mp3
    │   │   │   │   ├── 24.mp3
    │   │   │   │   ├── 25.mp3
    │   │   │   │   ├── 26.mp3
    │   │   │   │   ├── 27.mp3
    │   │   │   │   ├── 28.mp3
    │   │   │   │   ├── 29.mp3
    │   │   │   │   ├── 30.mp3
    │   │   │   │   ├── 31.mp3
    │   │   │   │   ├── 32.mp3
    │   │   │   │   ├── 33.mp3
    │   │   │   │   ├── 34.mp3
    │   │   │   │   ├── 35.mp3
    │   │   │   │   ├── 36.mp3
    │   │   │   │   ├── 37.mp3
    │   │   │   │   ├── 38.mp3
    │   │   │   │   ├── 39.mp3
    │   │   │   │   ├── 40.mp3
    │   │   │   │   ├── 41.mp3
    │   │   │   │   ├── 42.mp3
    │   │   │   │   ├── 43.mp3
    │   │   │   │   ├── 44.mp3
    │   │   │   │   ├── 45.mp3
    │   │   │   │   ├── 46.mp3
    │   │   │   │   ├── 47.mp3
    │   │   │   │   ├── 48.mp3
    │   │   │   │   ├── 49.mp3
    │   │   │   │   ├── 50.mp3
    │   │   │   │   ├── 51.mp3
    │   │   │   │   ├── 52.mp3
    │   │   │   │   ├── 53.mp3
    │   │   │   │   ├── 54.mp3
    │   │   │   │   ├── 55.mp3
    │   │   │   │   ├── 56.mp3
    │   │   │   │   ├── 57.mp3
    │   │   │   │   ├── 58.mp3
    │   │   │   │   ├── 59.mp3
    │   │   │   │   ├── 60.mp3
    │   │   │   │   └── 61.mp3
    │   │   │   ├── scripts
    │   │   │   │   ├── _game.lua
    │   │   │   │   ├── assault.lua
    │   │   │   │   ├── cut3.lua
    │   │   │   │   ├── floating.lua
    │   │   │   │   ├── house.lua
    │   │   │   │   └── monastry.lua
    │   │   │   ├── catalog_item_actions.csv
    │   │   │   ├── catalog_lara_anims.csv
    │   │   │   ├── catalog_lara_states.csv
    │   │   │   ├── catalog_music.csv
    │   │   │   ├── catalog_objects.csv
    │   │   │   ├── catalog_samples.csv
    │   │   │   ├── gameflow.json5
    │   │   │   ├── inv_ring.json5
    │   │   │   ├── main.sfx
    │   │   │   ├── strings-de.json5
    │   │   │   ├── strings-en-gb.json5
    │   │   │   ├── strings-es.json5
    │   │   │   ├── strings-fr.json5
    │   │   │   ├── strings-gd.json5
    │   │   │   ├── strings-it.json5
    │   │   │   ├── strings-pl.json5
    │   │   │   ├── strings-ru.json5
    │   │   │   ├── strings-uk.json5
    │   │   │   ├── strings.json5
    │   │   │   └── weapons.json5
    │   │   ├── tr2-gm
    │   │   │   ├── images
    │   │   │   │   ├── 3x2
    │   │   │   │   │   ├── credit00_gm.webp
    │   │   │   │   │   ├── credit07_gm.webp
    │   │   │   │   │   ├── gm_level1.webp
    │   │   │   │   │   ├── gm_level2.webp
    │   │   │   │   │   ├── gm_level3.webp
    │   │   │   │   │   ├── gm_level4.webp
    │   │   │   │   │   ├── gm_level5.webp
    │   │   │   │   │   ├── legal_eu_gm.webp
    │   │   │   │   │   ├── legal_us_gm.webp
    │   │   │   │   │   ├── title_eu_gm.webp
    │   │   │   │   │   └── title_us_gm.webp
    │   │   │   │   ├── 4x3
    │   │   │   │   │   ├── credit00_gm.webp
    │   │   │   │   │   ├── credit07_gm.webp
    │   │   │   │   │   ├── gm_level1.webp
    │   │   │   │   │   ├── gm_level2.webp
    │   │   │   │   │   ├── gm_level3.webp
    │   │   │   │   │   ├── gm_level4.webp
    │   │   │   │   │   ├── gm_level5.webp
    │   │   │   │   │   ├── legal_eu_gm.webp
    │   │   │   │   │   ├── legal_us_gm.webp
    │   │   │   │   │   ├── title_eu_gm.webp
    │   │   │   │   │   └── title_us_gm.webp
    │   │   │   │   ├── og
    │   │   │   │   │   └── pc
    │   │   │   │   │       ├── credit00_gm.webp
    │   │   │   │   │       ├── credit07_gm.webp
    │   │   │   │   │       ├── title_eu_gm.webp
    │   │   │   │   │       └── title_us_gm.webp
    │   │   │   │   ├── credit00_gm.webp
    │   │   │   │   ├── credit07_gm.webp
    │   │   │   │   ├── gm_level1.webp
    │   │   │   │   ├── gm_level2.webp
    │   │   │   │   ├── gm_level3.webp
    │   │   │   │   ├── gm_level4.webp
    │   │   │   │   ├── gm_level5.webp
    │   │   │   │   ├── legal_eu_gm.webp
    │   │   │   │   ├── legal_us_gm.webp
    │   │   │   │   ├── title_eu_gm.webp
    │   │   │   │   └── title_us_gm.webp
    │   │   │   ├── levels
    │   │   │   │   ├── level1.tr2
    │   │   │   │   ├── level2.tr2
    │   │   │   │   ├── level3.tr2
    │   │   │   │   ├── level4.tr2
    │   │   │   │   ├── level5.tr2
    │   │   │   │   └── title.tr2
    │   │   │   ├── scripts
    │   │   │   │   ├── _game.lua
    │   │   │   │   ├── level1.lua
    │   │   │   │   ├── level3.lua
    │   │   │   │   └── level4.lua
    │   │   │   ├── gameflow.json5
    │   │   │   ├── main.sfx
    │   │   │   ├── strings-de.json5
    │   │   │   ├── strings-es.json5
    │   │   │   ├── strings-fr.json5
    │   │   │   ├── strings-gd.json5
    │   │   │   ├── strings-it.json5
    │   │   │   ├── strings-pl.json5
    │   │   │   ├── strings-ru.json5
    │   │   │   ├── strings-uk.json5
    │   │   │   └── strings.json5
    │   │   ├── tr2-level
    │   │   │   ├── gameflow.json5
    │   │   │   ├── strings-de.json5
    │   │   │   ├── strings-es.json5
    │   │   │   ├── strings-fr.json5
    │   │   │   ├── strings-gd.json5
    │   │   │   ├── strings-it.json5
    │   │   │   ├── strings-pl.json5
    │   │   │   ├── strings-ru.json5
    │   │   │   ├── strings-uk.json5
    │   │   │   └── strings.json5
    │   │   ├── tr3
    │   │   │   ├── audio
    │   │   │   │   └── cdaudio.wad
    │   │   │   ├── cuts
    │   │   │   │   ├── cut1.tr2
    │   │   │   │   ├── cut2.tr2
    │   │   │   │   ├── cut3.tr2
    │   │   │   │   ├── cut4.tr2
    │   │   │   │   ├── cut5.tr2
    │   │   │   │   ├── cut6.tr2
    │   │   │   │   ├── cut7.tr2
    │   │   │   │   ├── cut8.tr2
    │   │   │   │   ├── cut9.tr2
    │   │   │   │   ├── cut11.tr2
    │   │   │   │   └── cut12.tr2
    │   │   │   ├── fmv
    │   │   │   │   ├── crsh_eng.rpl
    │   │   │   │   ├── endgame.rpl
    │   │   │   │   ├── intr_eng.rpl
    │   │   │   │   ├── logo.rpl
    │   │   │   │   └── sail_eng.rpl
    │   │   │   ├── images
    │   │   │   │   ├── 3x2
    │   │   │   │   │   ├── antarc.webp
    │   │   │   │   │   ├── credit01.webp
    │   │   │   │   │   ├── credit02.webp
    │   │   │   │   │   ├── credit03.webp
    │   │   │   │   │   ├── credit04.webp
    │   │   │   │   │   ├── credit05.webp
    │   │   │   │   │   ├── credit06.webp
    │   │   │   │   │   ├── credit07.webp
    │   │   │   │   │   ├── credit08.webp
    │   │   │   │   │   ├── credit09.webp
    │   │   │   │   │   ├── house.webp
    │   │   │   │   │   ├── india.webp
    │   │   │   │   │   ├── legal_eu.webp
    │   │   │   │   │   ├── legal_us.webp
    │   │   │   │   │   ├── london.webp
    │   │   │   │   │   ├── nevada.webp
    │   │   │   │   │   ├── southpac.webp
    │   │   │   │   │   ├── theend2.webp
    │   │   │   │   │   ├── theend.webp
    │   │   │   │   │   ├── title_eu.webp
    │   │   │   │   │   └── title_us.webp
    │   │   │   │   ├── 4x3
    │   │   │   │   │   ├── antarc.webp
    │   │   │   │   │   ├── credit01.webp
    │   │   │   │   │   ├── credit02.webp
    │   │   │   │   │   ├── credit03.webp
    │   │   │   │   │   ├── credit04.webp
    │   │   │   │   │   ├── credit05.webp
    │   │   │   │   │   ├── credit06.webp
    │   │   │   │   │   ├── credit07.webp
    │   │   │   │   │   ├── credit08.webp
    │   │   │   │   │   ├── credit09.webp
    │   │   │   │   │   ├── house.webp
    │   │   │   │   │   ├── india.webp
    │   │   │   │   │   ├── legal_eu.webp
    │   │   │   │   │   ├── legal_us.webp
    │   │   │   │   │   ├── london.webp
    │   │   │   │   │   ├── nevada.webp
    │   │   │   │   │   ├── southpac.webp
    │   │   │   │   │   ├── theend2.webp
    │   │   │   │   │   ├── theend.webp
    │   │   │   │   │   ├── title_eu.webp
    │   │   │   │   │   └── title_us.webp
    │   │   │   │   ├── og
    │   │   │   │   │   └── pc
    │   │   │   │   │       ├── antarc.webp
    │   │   │   │   │       ├── credit01.webp
    │   │   │   │   │       ├── credit02.webp
    │   │   │   │   │       ├── credit03.webp
    │   │   │   │   │       ├── credit04.webp
    │   │   │   │   │       ├── credit05.webp
    │   │   │   │   │       ├── credit06.webp
    │   │   │   │   │       ├── credit07.webp
    │   │   │   │   │       ├── credit08.webp
    │   │   │   │   │       ├── credit09.webp
    │   │   │   │   │       ├── house.webp
    │   │   │   │   │       ├── india.webp
    │   │   │   │   │       ├── legal_eu.webp
    │   │   │   │   │       ├── legal_us.webp
    │   │   │   │   │       ├── london.webp
    │   │   │   │   │       ├── nevada.webp
    │   │   │   │   │       ├── southpac.webp
    │   │   │   │   │       ├── theend2.webp
    │   │   │   │   │       ├── theend.webp
    │   │   │   │   │       ├── title_eu.webp
    │   │   │   │   │       └── title_us.webp
    │   │   │   │   ├── antarc.webp
    │   │   │   │   ├── credit01.webp
    │   │   │   │   ├── credit02.webp
    │   │   │   │   ├── credit03.webp
    │   │   │   │   ├── credit04.webp
    │   │   │   │   ├── credit05.webp
    │   │   │   │   ├── credit06.webp
    │   │   │   │   ├── credit07.webp
    │   │   │   │   ├── credit08.webp
    │   │   │   │   ├── credit09.webp
    │   │   │   │   ├── house.webp
    │   │   │   │   ├── india.webp
    │   │   │   │   ├── legal_eu.webp
    │   │   │   │   ├── legal_us.webp
    │   │   │   │   ├── london.webp
    │   │   │   │   ├── nevada.webp
    │   │   │   │   ├── southpac.webp
    │   │   │   │   ├── theend2.webp
    │   │   │   │   ├── theend.webp
    │   │   │   │   ├── title_eu.webp
    │   │   │   │   └── title_us.webp
    │   │   │   ├── injections
    │   │   │   │   ├── alarm_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── aldwych_demo
    │   │   │   │   │   ├── demo_data.bin
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── aldwych_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── animating_bounds
    │   │   │   │   │   ├── aldwych.txt
    │   │   │   │   │   ├── area51.txt
    │   │   │   │   │   ├── cliff.txt
    │   │   │   │   │   ├── coastal.txt
    │   │   │   │   │   ├── compound.txt
    │   │   │   │   │   ├── crash.txt
    │   │   │   │   │   ├── ganges.txt
    │   │   │   │   │   ├── luds.txt
    │   │   │   │   │   ├── mines.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── nevada.txt
    │   │   │   │   │   ├── stpaul.txt
    │   │   │   │   │   ├── thames.txt
    │   │   │   │   │   └── undersea.txt
    │   │   │   │   ├── antarc_airlock
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── antarc_door134_frames
    │   │   │   │   │   ├── frame_replace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── antarc_sky
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── antarc_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── antarc_wheel_frames
    │   │   │   │   │   ├── frame_replace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── area51_sky
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── bat_sprites
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── binoculars
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cavern_door131_frames
    │   │   │   │   │   ├── frame_replace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cavern_sky
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── city_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cliff_door132_frames
    │   │   │   │   │   ├── frame_replace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── coastal_airlock
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── coastal_sky
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── coastal_spike_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── coastal_wheel_frames
    │   │   │   │   │   ├── frame_replace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── common_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── compound_cine
    │   │   │   │   │   ├── cinematic_frames.bin
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── controls_models
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── crash_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── crash_sky
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── crystal
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── crystals
    │   │   │   │   │   ├── cliff.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── reunion.txt
    │   │   │   │   │   ├── scotland.txt
    │   │   │   │   │   ├── undersea.txt
    │   │   │   │   │   ├── willsden.txt
    │   │   │   │   │   └── zoo.txt
    │   │   │   │   ├── cut1_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut2_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut3_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut4_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut5_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut5_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── cut6_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── floor_edits.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut7_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut8_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut9_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── cut11_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── cut12_setup
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── drill_collision
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── fd
    │   │   │   │   │   ├── aldwych.txt
    │   │   │   │   │   ├── coastal.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── scotland.txt
    │   │   │   │   │   ├── tinnos.txt
    │   │   │   │   │   └── undersea.txt
    │   │   │   │   ├── fish_sprites
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── flames
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── reunion.txt
    │   │   │   │   │   └── tinnos.txt
    │   │   │   │   ├── flamethrower_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── floor_data_fixes
    │   │   │   │   │   ├── antarc.txt
    │   │   │   │   │   ├── cavern.txt
    │   │   │   │   │   ├── compound.txt
    │   │   │   │   │   ├── gym.txt
    │   │   │   │   │   ├── jungle.txt
    │   │   │   │   │   ├── luds.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── thames.txt
    │   │   │   │   ├── font
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── ganges_demo
    │   │   │   │   │   ├── demo_data.bin
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── ganges_door131_frames
    │   │   │   │   │   ├── frame_replace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── globe_model
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── gym_sky
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── gym_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── room_edit_meta.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── hiss_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── india_sky
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── infada_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── inv_background
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── item_rotation_fixes
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── temple.txt
    │   │   │   │   ├── jungle_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── lara_animations
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_extra
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_guns
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   └── 0003.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_gym_guns
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   ├── 0005.wav
    │   │   │   │   │   │   ├── 0006.wav
    │   │   │   │   │   │   ├── 0007.wav
    │   │   │   │   │   │   ├── 0008.wav
    │   │   │   │   │   │   ├── 0009.wav
    │   │   │   │   │   │   ├── 0010.wav
    │   │   │   │   │   │   ├── 0011.wav
    │   │   │   │   │   │   ├── 0012.wav
    │   │   │   │   │   │   ├── 0013.wav
    │   │   │   │   │   │   └── 0014.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_outfits
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   └── 0004.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_rifle_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── london_sky
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── luds_diver_animation
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── madubu_spike_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── menu_artefacts
    │   │   │   │   │   ├── frame_replace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── menu_artefacts_london
    │   │   │   │   │   ├── frame_replace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── mines_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── floor_edits.txt
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   ├── mesh_edits.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── room_edit_meta.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── misc_sprites
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── nevada_demo
    │   │   │   │   │   ├── demo_data.bin
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── nevada_door132_frames
    │   │   │   │   │   ├── frame_replace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── nevada_sky
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── patrol
    │   │   │   │   │   ├── area51.txt
    │   │   │   │   │   ├── compound.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── pda_model
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── pickup_aid
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── pickup_meshes
    │   │   │   │   │   ├── cavern.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── puna.txt
    │   │   │   │   ├── pipeman_sfx
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── rapids_sky
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── scotland_sky
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── sparks_gfx
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── stpaul_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── frames.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── texture_fixes
    │   │   │   │   │   ├── area51
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       └── overwrite_0000.png
    │   │   │   │   │   ├── compound
    │   │   │   │   │   │   └── textures
    │   │   │   │   │   │       └── overwrite_0000.png
    │   │   │   │   │   ├── aldwych.txt
    │   │   │   │   │   ├── area51.txt
    │   │   │   │   │   ├── cavern.txt
    │   │   │   │   │   ├── caves.txt
    │   │   │   │   │   ├── cliff.txt
    │   │   │   │   │   ├── coastal.txt
    │   │   │   │   │   ├── compound.txt
    │   │   │   │   │   ├── crash.txt
    │   │   │   │   │   ├── ganges.txt
    │   │   │   │   │   ├── luds.txt
    │   │   │   │   │   ├── madubu.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── nevada.txt
    │   │   │   │   │   ├── puna.txt
    │   │   │   │   │   ├── reunion.txt
    │   │   │   │   │   ├── scotland.txt
    │   │   │   │   │   ├── temple.txt
    │   │   │   │   │   ├── thames.txt
    │   │   │   │   │   ├── title.txt
    │   │   │   │   │   ├── undersea.txt
    │   │   │   │   │   └── willsden.txt
    │   │   │   │   ├── tinnos_cameras
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── tinnos_textures
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── train
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── undersea.txt
    │   │   │   │   │   └── zoo.txt
    │   │   │   │   ├── undersea_animating_ext
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── undersea_objects
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── undersea_pickup_meshes
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── undersea_wheel_frames
    │   │   │   │   │   ├── frame_replace.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── water_sfx
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── willsden_heli
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── winston_model
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   ├── 0004.wav
    │   │   │   │   │   │   ├── 0005.wav
    │   │   │   │   │   │   ├── 0006.wav
    │   │   │   │   │   │   ├── 0007.wav
    │   │   │   │   │   │   ├── 0008.wav
    │   │   │   │   │   │   ├── 0009.wav
    │   │   │   │   │   │   ├── 0010.wav
    │   │   │   │   │   │   ├── 0011.wav
    │   │   │   │   │   │   ├── 0012.wav
    │   │   │   │   │   │   ├── 0013.wav
    │   │   │   │   │   │   └── 0014.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   └── zoo_textures
    │   │   │   │       ├── content.wad2
    │   │   │   │       ├── floor_edits.txt
    │   │   │   │       ├── mesh_edits.txt
    │   │   │   │       ├── mod.txt
    │   │   │   │       └── room_edits.txt
    │   │   │   ├── levels
    │   │   │   │   ├── antarc.tr2
    │   │   │   │   ├── area51.tr2
    │   │   │   │   ├── chamber.tr2
    │   │   │   │   ├── city.tr2
    │   │   │   │   ├── compound.tr2
    │   │   │   │   ├── crash.tr2
    │   │   │   │   ├── house.tr2
    │   │   │   │   ├── jungle.tr2
    │   │   │   │   ├── mines.tr2
    │   │   │   │   ├── nevada.tr2
    │   │   │   │   ├── office.tr2
    │   │   │   │   ├── quadchas.tr2
    │   │   │   │   ├── rapids.tr2
    │   │   │   │   ├── roofs.tr2
    │   │   │   │   ├── sewer.tr2
    │   │   │   │   ├── shore.tr2
    │   │   │   │   ├── stpaul.tr2
    │   │   │   │   ├── temple.tr2
    │   │   │   │   ├── title.tr2
    │   │   │   │   ├── tonyboss.tr2
    │   │   │   │   ├── tower.tr2
    │   │   │   │   └── triboss.tr2
    │   │   │   ├── modules
    │   │   │   │   └── quest_items.lua
    │   │   │   ├── scripts
    │   │   │   │   ├── _game.lua
    │   │   │   │   ├── antarc.lua
    │   │   │   │   ├── area51.lua
    │   │   │   │   ├── chamber.lua
    │   │   │   │   ├── city.lua
    │   │   │   │   ├── compound.lua
    │   │   │   │   ├── crash.lua
    │   │   │   │   ├── cut3.lua
    │   │   │   │   ├── cut8.lua
    │   │   │   │   ├── house.lua
    │   │   │   │   ├── jungle.lua
    │   │   │   │   ├── mines.lua
    │   │   │   │   ├── nevada.lua
    │   │   │   │   ├── office.lua
    │   │   │   │   ├── quadchas.lua
    │   │   │   │   ├── rapids.lua
    │   │   │   │   ├── roofs.lua
    │   │   │   │   ├── sewer.lua
    │   │   │   │   ├── shore.lua
    │   │   │   │   ├── temple.lua
    │   │   │   │   ├── tonyboss.lua
    │   │   │   │   ├── tower.lua
    │   │   │   │   └── triboss.lua
    │   │   │   ├── catalog_item_actions.csv
    │   │   │   ├── catalog_lara_anims.csv
    │   │   │   ├── catalog_lara_states.csv
    │   │   │   ├── catalog_music.csv
    │   │   │   ├── catalog_objects.csv
    │   │   │   ├── catalog_samples.csv
    │   │   │   ├── gameflow.json5
    │   │   │   ├── inv_ring.json5
    │   │   │   ├── main.sfx
    │   │   │   ├── strings-de.json5
    │   │   │   ├── strings-es.json5
    │   │   │   ├── strings-fr.json5
    │   │   │   ├── strings-gd.json5
    │   │   │   ├── strings-it.json5
    │   │   │   ├── strings-pl.json5
    │   │   │   ├── strings-ru.json5
    │   │   │   ├── strings-uk.json5
    │   │   │   ├── strings.json5
    │   │   │   ├── tombpc.dat
    │   │   │   └── weapons.json5
    │   │   ├── tr3-la
    │   │   │   ├── images
    │   │   │   │   ├── 3x2
    │   │   │   │   │   ├── chunnel.webp
    │   │   │   │   │   ├── credit01_eu_la.webp
    │   │   │   │   │   ├── credit01_us_la.webp
    │   │   │   │   │   ├── credit02_la.webp
    │   │   │   │   │   ├── credit03_la.webp
    │   │   │   │   │   ├── credit04_la.webp
    │   │   │   │   │   ├── credit05_la.webp
    │   │   │   │   │   ├── credit06_la.webp
    │   │   │   │   │   ├── credit07_la.webp
    │   │   │   │   │   ├── credit08_la.webp
    │   │   │   │   │   ├── credit09_la.webp
    │   │   │   │   │   ├── highland.webp
    │   │   │   │   │   ├── legal_eu_la.webp
    │   │   │   │   │   ├── legal_us_la.webp
    │   │   │   │   │   ├── slinc.webp
    │   │   │   │   │   ├── theend2_la.webp
    │   │   │   │   │   ├── theend_la.webp
    │   │   │   │   │   ├── title_eu_la.webp
    │   │   │   │   │   ├── title_us_la.webp
    │   │   │   │   │   ├── undersea.webp
    │   │   │   │   │   ├── willard.webp
    │   │   │   │   │   └── zoo.webp
    │   │   │   │   ├── 4x3
    │   │   │   │   │   ├── chunnel.webp
    │   │   │   │   │   ├── credit01_eu_la.webp
    │   │   │   │   │   ├── credit01_us_la.webp
    │   │   │   │   │   ├── credit02_la.webp
    │   │   │   │   │   ├── credit03_la.webp
    │   │   │   │   │   ├── credit04_la.webp
    │   │   │   │   │   ├── credit05_la.webp
    │   │   │   │   │   ├── credit06_la.webp
    │   │   │   │   │   ├── credit07_la.webp
    │   │   │   │   │   ├── credit08_la.webp
    │   │   │   │   │   ├── credit09_la.webp
    │   │   │   │   │   ├── highland.webp
    │   │   │   │   │   ├── legal_eu_la.webp
    │   │   │   │   │   ├── legal_us_la.webp
    │   │   │   │   │   ├── slinc.webp
    │   │   │   │   │   ├── title_eu_la.webp
    │   │   │   │   │   ├── title_us_la.webp
    │   │   │   │   │   ├── undersea.webp
    │   │   │   │   │   ├── willard.webp
    │   │   │   │   │   └── zoo.webp
    │   │   │   │   ├── og
    │   │   │   │   │   └── pc
    │   │   │   │   │       ├── chunnel.webp
    │   │   │   │   │       ├── credit01_us_la.webp
    │   │   │   │   │       ├── credit02_la.webp
    │   │   │   │   │       ├── credit03_la.webp
    │   │   │   │   │       ├── credit04_la.webp
    │   │   │   │   │       ├── credit05_la.webp
    │   │   │   │   │       ├── credit06_la.webp
    │   │   │   │   │       ├── credit07_la.webp
    │   │   │   │   │       ├── credit08_la.webp
    │   │   │   │   │       ├── credit09_la.webp
    │   │   │   │   │       ├── highland.webp
    │   │   │   │   │       ├── legal_eu_la.webp
    │   │   │   │   │       ├── slinc.webp
    │   │   │   │   │       ├── theend_la.webp
    │   │   │   │   │       ├── title_eu_la.webp
    │   │   │   │   │       ├── undersea.webp
    │   │   │   │   │       ├── willard.webp
    │   │   │   │   │       └── zoo.webp
    │   │   │   │   ├── chunnel.webp
    │   │   │   │   ├── credit01_eu_la.webp
    │   │   │   │   ├── credit01_us_la.webp
    │   │   │   │   ├── credit02_la.webp
    │   │   │   │   ├── credit03_la.webp
    │   │   │   │   ├── credit04_la.webp
    │   │   │   │   ├── credit05_la.webp
    │   │   │   │   ├── credit06_la.webp
    │   │   │   │   ├── credit07_la.webp
    │   │   │   │   ├── credit08_la.webp
    │   │   │   │   ├── credit09_la.webp
    │   │   │   │   ├── highland.webp
    │   │   │   │   ├── legal_eu_la.webp
    │   │   │   │   ├── legal_us_la.webp
    │   │   │   │   ├── slinc.webp
    │   │   │   │   ├── theend2_la.webp
    │   │   │   │   ├── theend_la.webp
    │   │   │   │   ├── title_eu_la.webp
    │   │   │   │   ├── title_us_la.webp
    │   │   │   │   ├── undersea.webp
    │   │   │   │   ├── willard.webp
    │   │   │   │   └── zoo.webp
    │   │   │   ├── levels
    │   │   │   │   ├── chunnel.tr2
    │   │   │   │   ├── scotland.tr2
    │   │   │   │   ├── slinc.tr2
    │   │   │   │   ├── title.tr2
    │   │   │   │   ├── undersea.tr2
    │   │   │   │   ├── willsden.tr2
    │   │   │   │   └── zoo.tr2
    │   │   │   ├── scripts
    │   │   │   │   ├── _game.lua
    │   │   │   │   ├── chunnel.lua
    │   │   │   │   ├── scotland.lua
    │   │   │   │   ├── slinc.lua
    │   │   │   │   ├── undersea.lua
    │   │   │   │   └── zoo.lua
    │   │   │   ├── gameflow.json5
    │   │   │   ├── main.sfx
    │   │   │   ├── strings-de.json5
    │   │   │   ├── strings-es.json5
    │   │   │   ├── strings-fr.json5
    │   │   │   ├── strings-gd.json5
    │   │   │   ├── strings-it.json5
    │   │   │   ├── strings-pl.json5
    │   │   │   ├── strings-ru.json5
    │   │   │   ├── strings-uk.json5
    │   │   │   └── strings.json5
    │   │   ├── tr3-level
    │   │   │   ├── gameflow.json5
    │   │   │   ├── strings-de.json5
    │   │   │   ├── strings-es.json5
    │   │   │   ├── strings-fr.json5
    │   │   │   ├── strings-gd.json5
    │   │   │   ├── strings-it.json5
    │   │   │   ├── strings-pl.json5
    │   │   │   ├── strings-ru.json5
    │   │   │   ├── strings-uk.json5
    │   │   │   └── strings.json5
    │   │   ├── tr4
    │   │   │   ├── injections
    │   │   │   │   ├── animating_bounds
    │   │   │   │   │   ├── burial.txt
    │   │   │   │   │   ├── guardian.txt
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── burial_textures
    │   │   │   │   │   ├── textures
    │   │   │   │   │   │   └── overwrite_0000.png
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   └── room_edits.txt
    │   │   │   │   ├── controls_models
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── floor_data_fixes
    │   │   │   │   │   ├── angkor.txt
    │   │   │   │   │   ├── burial.txt
    │   │   │   │   │   ├── guardian.txt
    │   │   │   │   │   ├── karnak.txt
    │   │   │   │   │   ├── lake.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── race.txt
    │   │   │   │   │   ├── seth.txt
    │   │   │   │   │   └── valley.txt
    │   │   │   │   ├── font
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── guide_gun
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── henchman_jeep
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── hypostyle_jeep
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── inventory_models
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   └── 0000.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_animations
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── lara_outfits
    │   │   │   │   │   ├── samples
    │   │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   │   ├── 0001.wav
    │   │   │   │   │   │   ├── 0002.wav
    │   │   │   │   │   │   ├── 0003.wav
    │   │   │   │   │   │   └── 0004.wav
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── mastabas_torch
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── pickup_aid
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── semerkhet_bolt
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── shadow_sprite
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── shell_casings
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── sparks_gfx
    │   │   │   │   │   ├── content.wad2
    │   │   │   │   │   └── mod.txt
    │   │   │   │   ├── texture_fixes
    │   │   │   │   │   ├── alexandria.txt
    │   │   │   │   │   ├── angkor.txt
    │   │   │   │   │   ├── guardian.txt
    │   │   │   │   │   ├── hypostyle.txt
    │   │   │   │   │   ├── karnak.txt
    │   │   │   │   │   ├── kv5.txt
    │   │   │   │   │   ├── mod.txt
    │   │   │   │   │   ├── race.txt
    │   │   │   │   │   ├── semerkhet.txt
    │   │   │   │   │   ├── seth.txt
    │   │   │   │   │   └── valley.txt
    │   │   │   │   └── title_textures
    │   │   │   │       ├── textures
    │   │   │   │       │   └── overwrite_0000.png
    │   │   │   │       ├── content.wad2
    │   │   │   │       ├── floor_edits.txt
    │   │   │   │       ├── mesh_edits.txt
    │   │   │   │       └── mod.txt
    │   │   │   ├── modules
    │   │   │   │   ├── cutscenes.lua
    │   │   │   │   ├── expanding_blocks.lua
    │   │   │   │   ├── fog.lua
    │   │   │   │   ├── inv_setup.lua
    │   │   │   │   ├── logo.lua
    │   │   │   │   ├── race_timer.lua
    │   │   │   │   └── start_screen.lua
    │   │   │   ├── scripts
    │   │   │   │   ├── _game.lua
    │   │   │   │   ├── alexhub2.lua
    │   │   │   │   ├── alexhub.lua
    │   │   │   │   ├── ang_race.lua
    │   │   │   │   ├── angkor1.lua
    │   │   │   │   ├── bikebit.lua
    │   │   │   │   ├── citnew.lua
    │   │   │   │   ├── cortyard.lua
    │   │   │   │   ├── csplit1.lua
    │   │   │   │   ├── csplit2.lua
    │   │   │   │   ├── hall.lua
    │   │   │   │   ├── highstrt.lua
    │   │   │   │   ├── jeepchas.lua
    │   │   │   │   ├── jeepchs2.lua
    │   │   │   │   ├── joby1a.lua
    │   │   │   │   ├── joby2.lua
    │   │   │   │   ├── joby3a.lua
    │   │   │   │   ├── joby3b.lua
    │   │   │   │   ├── joby4a.lua
    │   │   │   │   ├── joby4b.lua
    │   │   │   │   ├── joby4c.lua
    │   │   │   │   ├── joby5a.lua
    │   │   │   │   ├── joby5b.lua
    │   │   │   │   ├── joby5c.lua
    │   │   │   │   ├── karnak1.lua
    │   │   │   │   ├── lake.lua
    │   │   │   │   ├── libend.lua
    │   │   │   │   ├── library.lua
    │   │   │   │   ├── lowstrt.lua
    │   │   │   │   ├── nutrench.lua
    │   │   │   │   ├── palaces2.lua
    │   │   │   │   ├── palaces.lua
    │   │   │   │   ├── semer2.lua
    │   │   │   │   ├── semer.lua
    │   │   │   │   ├── settomb1.lua
    │   │   │   │   ├── settomb2.lua
    │   │   │   │   ├── title.lua
    │   │   │   │   └── train.lua
    │   │   │   ├── catalog_item_actions.csv
    │   │   │   ├── catalog_lara_anims.csv
    │   │   │   ├── catalog_lara_states.csv
    │   │   │   ├── catalog_music.csv
    │   │   │   ├── catalog_music_files.csv
    │   │   │   ├── catalog_objects.csv
    │   │   │   ├── catalog_samples.csv
    │   │   │   ├── gameflow.json5
    │   │   │   ├── inv_ring.json5
    │   │   │   ├── strings-de.json5
    │   │   │   ├── strings-es.json5
    │   │   │   ├── strings-fr.json5
    │   │   │   ├── strings-gd.json5
    │   │   │   ├── strings-it.json5
    │   │   │   ├── strings-pl.json5
    │   │   │   ├── strings-ru.json5
    │   │   │   ├── strings-uk.json5
    │   │   │   ├── strings.json5
    │   │   │   └── weapons.json5
    │   │   └── tr4-level
    │   │       ├── gameflow.json5
    │   │       ├── strings-de.json5
    │   │       ├── strings-es.json5
    │   │       ├── strings-fr.json5
    │   │       ├── strings-gd.json5
    │   │       ├── strings-it.json5
    │   │       ├── strings-pl.json5
    │   │       ├── strings-ru.json5
    │   │       ├── strings-uk.json5
    │   │       └── strings.json5
    │   ├── modules
    │   │   ├── ui
    │   │   │   ├── flat_menu
    │   │   │   │   ├── arrows.lua
    │   │   │   │   ├── death.lua
    │   │   │   │   ├── init.lua
    │   │   │   │   ├── items.lua
    │   │   │   │   ├── list.lua
    │   │   │   │   ├── options.lua
    │   │   │   │   ├── pause.lua
    │   │   │   │   ├── saves.lua
    │   │   │   │   ├── sound.lua
    │   │   │   │   ├── stats.lua
    │   │   │   │   ├── strip.lua
    │   │   │   │   ├── text.lua
    │   │   │   │   └── title.lua
    │   │   │   ├── hud
    │   │   │   │   ├── overlay
    │   │   │   │   │   ├── ammo.lua
    │   │   │   │   │   ├── bars.lua
    │   │   │   │   │   ├── init.lua
    │   │   │   │   │   ├── photo_mode.lua
    │   │   │   │   │   ├── pickups.lua
    │   │   │   │   │   ├── place.lua
    │   │   │   │   │   ├── readouts.lua
    │   │   │   │   │   └── speedometer.lua
    │   │   │   │   ├── assault.lua
    │   │   │   │   └── legend.lua
    │   │   │   ├── ring
    │   │   │   │   ├── entries.lua
    │   │   │   │   ├── init.lua
    │   │   │   │   ├── motion.lua
    │   │   │   │   ├── screen.lua
    │   │   │   │   └── weapon.lua
    │   │   │   ├── screens
    │   │   │   │   ├── passport
    │   │   │   │   │   ├── book.lua
    │   │   │   │   │   ├── init.lua
    │   │   │   │   │   ├── pages.lua
    │   │   │   │   │   └── rows.lua
    │   │   │   │   ├── stats
    │   │   │   │   │   ├── box.lua
    │   │   │   │   │   ├── counts.lua
    │   │   │   │   │   ├── init.lua
    │   │   │   │   │   └── rows.lua
    │   │   │   │   ├── combine.lua
    │   │   │   │   ├── examine.lua
    │   │   │   │   ├── globe.lua
    │   │   │   │   ├── level_view.lua
    │   │   │   │   ├── pause.lua
    │   │   │   │   ├── picture.lua
    │   │   │   │   └── settings.lua
    │   │   │   ├── settings
    │   │   │   │   ├── color_editor.lua
    │   │   │   │   ├── controls.lua
    │   │   │   │   ├── dialog.lua
    │   │   │   │   ├── editor.lua
    │   │   │   │   ├── handlers.lua
    │   │   │   │   ├── preset_tab.lua
    │   │   │   │   ├── presets.lua
    │   │   │   │   ├── rows.lua
    │   │   │   │   └── tabs.lua
    │   │   │   ├── widgets
    │   │   │   │   ├── color.lua
    │   │   │   │   ├── hold_button.lua
    │   │   │   │   ├── loading_bar.lua
    │   │   │   │   ├── requester.lua
    │   │   │   │   ├── row_arrows.lua
    │   │   │   │   ├── tab_switch.lua
    │   │   │   │   ├── text_dialog.lua
    │   │   │   │   └── window.lua
    │   │   │   ├── accent.lua
    │   │   │   ├── ammo.lua
    │   │   │   ├── attachment.lua
    │   │   │   ├── captions.lua
    │   │   │   ├── compass.lua
    │   │   │   ├── controls_model.lua
    │   │   │   ├── delete_save.lua
    │   │   │   ├── fade.lua
    │   │   │   ├── level_start.lua
    │   │   │   ├── menu.lua
    │   │   │   ├── metrics.lua
    │   │   │   ├── ring_hints.lua
    │   │   │   ├── scroll.lua
    │   │   │   ├── title_page.lua
    │   │   │   └── value.lua
    │   │   ├── ammo_cycle.lua
    │   │   ├── inv_ring.lua
    │   │   ├── ngplus.lua
    │   │   ├── save_crystal.lua
    │   │   ├── secret_music.lua
    │   │   ├── timer.lua
    │   │   ├── water_color.lua
    │   │   └── weapons.lua
    │   ├── scripts
    │   │   ├── bignasty
    │   │   │   ├── bfg
    │   │   │   │   ├── samples
    │   │   │   │   │   ├── 0000.wav
    │   │   │   │   │   └── 0001.wav
    │   │   │   │   ├── content.wad2
    │   │   │   │   └── mod.txt
    │   │   │   └── init.lua
    │   │   ├── ammo_cycle.lua
    │   │   ├── inv_ring.lua
    │   │   ├── secret_music.lua
    │   │   ├── ui.lua
    │   │   └── weapons.lua
    │   └── icon.icns
    ├── _CodeSignature
    ├── Frameworks
    ├── Info.plist
    └── MacOS</code></pre>
</details>

# Extracting GOG / Steam disk images

Some digital releases still package the original games as disc images or
installer payloads instead of a ready-to-copy folder tree. If your purchase
contains files such as `.bin`, `.cue`, `.iso`, `GAME.BIN`, or `GAME.GOG`,
extract those first, then copy the resulting `data/`, `fmv/`, `music/`,
`audio/`, or `cuts/` folders into TRX using the mapping below.

- **On Windows**
  - For `.iso` images, mount them in Explorer or open them with 7-Zip and copy
    the files out.
  - For `.bin` / `.cue` images, use a disc-image tool such as UltraISO or
    WinCDEmu to open or mount the image, then copy the files out.
  - For GOG installer payloads such as `GAME.GOG`, tools like UniExtract can
    unpack the contents without running the original installer.
- **On Linux**
  - For GOG installers, `innoextract` can unpack the files directly.
  - For `.iso` images, mount them or open them with an archive tool and copy
    the files out.
  - For `.bin` / `.cue` images, first convert or mount the image with a tool
    such as `bchunk` or `bin2iso`, then extract the files from the resulting
    image.

Once extracted, use the folder mapping below.

# Manually copying original game files

Please do not copy your original files into top-level `data/`, `fmv/`,
`music/`, `audio/`, or `cuts/` directories. Instead, place them in the
following structure:

- **Tomb Raider 1**
  - `data/*.phd` → `games/tr1/levels/*.phd`
  - `fmv/*` → `games/tr1/fmv/*`
  - `music/*` → `games/tr1/music/*`
- **Tomb Raider 1: Unfinished Business**
  - `data/cat.phd` → `games/tr1-ub/levels/cat.phd`
  - `data/egypt.phd` → `games/tr1-ub/levels/egypt.phd`
  - `data/end.phd` → `games/tr1-ub/levels/end.phd`
  - `data/end2.phd` → `games/tr1-ub/levels/end2.phd`
- **Tomb Raider 2**
  - `data/*.tr2` → `games/tr2/levels/*.tr2`
  - `data/main.sfx` → `games/tr2/main.sfx`
  - `fmv/*` → `games/tr2/fmv/*`
  - `music/*.mp3` → `games/tr2/music/*.mp3`
- **Tomb Raider 2: Golden Mask**
  - `data/level1.tr2` → `games/tr2-gm/levels/level1.tr2`
  - `data/level2.tr2` → `games/tr2-gm/levels/level2.tr2`
  - `data/level3.tr2` → `games/tr2-gm/levels/level3.tr2`
  - `data/level4.tr2` → `games/tr2-gm/levels/level4.tr2`
  - `data/level5.tr2` → `games/tr2-gm/levels/level5.tr2`
  - `data/title.tr2` → `games/tr2-gm/levels/title.tr2`
  - `data/main.sfx` → `games/tr2-gm/main.sfx`
- **Tomb Raider 3**
  - `data/*.tr2` → `games/tr3/levels/*.tr2`
  - `data/main.sfx` → `games/tr3/main.sfx`
  - `audio/cdaudio.wad` → `games/tr3/audio/cdaudio.wad`
  - `cuts/*.tr2` → `games/tr3/cuts/*.tr2`
  - `fmv/*` → `games/tr3/fmv/*`
- **Tomb Raider 3: The Lost Artifact**
  - `data/chunnel.tr2` → `games/tr3-la/levels/chunnel.tr2`
  - `data/scotland.tr2` → `games/tr3-la/levels/scotland.tr2`
  - `data/slinc.tr2` → `games/tr3-la/levels/slinc.tr2`
  - `data/undersea.tr2` → `games/tr3-la/levels/undersea.tr2`
  - `data/willsden.tr2` → `games/tr3-la/levels/willsden.tr2`
  - `data/zoo.tr2` → `games/tr3-la/levels/zoo.tr2`
  - `data/title.tr2` → `games/tr3-la/levels/title.tr2`
  - `data/main.sfx` → `games/tr3-la/main.sfx`

When in doubt, please refer to the "Verifying installation" detailed file
listings that show where each individual file should go.

# Adding other dubs

Each original release shipped one dub on its disc. TRX plays the files you
copied as they are, and can also hold the FMVs, music and speech of other dubs
next to them, so that you can switch between them in Sound → Voice language.

Put a dub in a folder named after its language code inside the folder its
retail files go to. The Italian TR3 FMVs go in `games/tr3/fmv/it/`, and the
Italian TR4 speech in `games/tr4/audio/it/`. A dub only needs the files that
differ: anything it leaves out plays from the retail files.

Voice language offers:

- **Auto**: the dub of the text language where it is installed, and the
  retail files otherwise.
- **Retail**: the files you copied, ignoring any dub folders.
- each dub found in a dub folder, or named by the game flow, such as the
  Italian TR3 FMVs.

A change takes effect from the next FMV or track that plays. A TR2 or TR3
`cdaudio` file is picked when the game starts.
