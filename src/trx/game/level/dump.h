#pragma once

// Writes a text description of the level that is loaded, after all
// injections apply, to path. The text names no index of a mesh, texture,
// animation or atlas position, so that two builds of one level can be
// compared line by line: a face shows the pixels of its texture, and an
// animation reference names the object that owns the animation.
void Level_Dump(const char *path);
