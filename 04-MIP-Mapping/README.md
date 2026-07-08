# 04 · MIP Mapping

Texture **minification** filtering: how mipmaps and the choice of filter remove the shimmering /
aliasing you get when a textured surface recedes into the distance. Part of
[Real-Time Rendering (CS7GV3)](../).

[![Watch the demo](https://img.youtube.com/vi/W6UkTBf1Xc8/hqdefault.jpg)](https://youtu.be/W6UkTBf1Xc8)

## Technique
Mipmaps are precomputed down-scaled copies of a texture; when a textured surface is far away the GPU
samples a smaller level so many texels average into one pixel. This demo builds the mip chain
(`glGenerateMipmap`) and exposes the **`GL_TEXTURE_MIN_FILTER`** so you can compare, in real time:

- **No mipmaps** (`GL_LINEAR`) — baseline aliasing / moiré on distant surfaces.
- **Nearest-mipmap** (`GL_NEAREST_MIPMAP_NEAREST`) — visible seams between levels.
- **Bilinear** (`GL_LINEAR_MIPMAP_NEAREST`) — smooth within a level, snaps between levels.
- **Trilinear** (`GL_LINEAR_MIPMAP_LINEAR`) — interpolates *across* levels too; smoothest result.

A **LOD-bias** control nudges which mip level is chosen, making over-/under-blurring obvious.

## Shader-side / GL highlight (`Texture.cpp`)
```cpp
// minMapType selects the minification filter at texture-creation time
if (minMapType == 2) glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
else if (minMapType == 1) glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);  // bilinear
else glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);                        // trilinear
...
glGenerateMipmap(GL_TEXTURE_2D);   // build the mip chain
```

## Controls
ImGui **"Mip Map Controls"** panel: radio buttons for the filter mode + a LOD-bias slider. Mouse +
`WASD` fly-camera to drive surfaces into the distance where the difference is clearest.

## Files
`Texture.cpp` / `Model.h` (filter + LOD-bias plumbing) · `Main.cpp` (UI) · shaders (`*.frag/.vert`)
· `skybox/`.

> The large PBR test models (`spaceship`, `pipes`, `checkered_tiles`) are omitted from the repo for
> size — the demo video shows them in motion.
