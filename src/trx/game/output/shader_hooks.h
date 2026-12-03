#pragma once

// Starts to put the snippets of the mods in the shipped shaders.
void Output_ShaderHooks_Init(void);

// Puts the snippets that mods add to the shader hooks in the shipped shaders,
// and builds the programs again when the snippets change, such as when a
// setting opens or closes the gate of a mod. Reads each snippet file once. A
// snippet that does not compile drops its shader call, and the program is
// built without it.
void Output_ShaderHooks_Apply(void);

void Output_ShaderHooks_Shutdown(void);
