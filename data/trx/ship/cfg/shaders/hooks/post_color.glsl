// Changes the color of each pixel of the scene, after the palette and the
// dithering. The snippets that mods add with shader(post_color, ...) go in
// place of the hook line, in their order. Each snippet runs in a block of its
// own: it reads and changes color, and texel is the position of the pixel in
// the scene texture uTex0.
vec3 postColor(vec3 color, vec2 texel)
{
#pragma hook
    return color;
}
