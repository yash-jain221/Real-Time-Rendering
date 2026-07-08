# 03 · Normal Mapping

Adding high-frequency surface detail without extra geometry via **tangent-space normal / bump
mapping**. Part of [Real-Time Rendering (CS7GV3)](../).

[![Watch the demo](https://img.youtube.com/vi/7km0BRzhIT0/hqdefault.jpg)](https://youtu.be/7km0BRzhIT0)

## Technique
The mesh normal is perturbed per-fragment so a flat surface *looks* bumpy under lighting:
1. Sample the height/normal texture and estimate the surface slope with **finite differences** of
   neighbouring texels (scaled by an adjustable `bumpScale`).
2. Build a tangent-space normal from those slopes.
3. Transform it into world space with the interpolated **TBN** (tangent, bitangent, normal) basis
   passed from the vertex shader.
4. Light it with a Blinn-Phong term. A toggle switches normal mapping on/off for a clean
   before/after comparison.

## Shader highlight (`normal.frag`)
```glsl
float height      = texture(normal0, TexCoords).r;
vec2  texelSize   = 1.0 / textureSize(normal0, 0);
float heightRight = texture(normal0, TexCoords + vec2(texelSize.x, 0.0)).r;
float heightUp    = texture(normal0, TexCoords + vec2(0.0, texelSize.y)).r;

vec3 tangentNormal = normalize(vec3((height - heightRight) * bumpScale,
                                    (height - heightUp)    * bumpScale,
                                    1.0));
vec3 normal = normalize(TBN * tangentNormal);   // tangent space to world space
```

## Controls
ImGui to toggle normal mapping, adjust `bumpScale` and light intensity/position. Mouse plus `WASD`
fly-camera. Test asset: a cube with a tiled normal/height map (`r_normal_cube/`).

## Files
`normal.frag` (bump mapping), `model.vert` (builds TBN), `phong.frag`, `default.*`, `skybox.*`,
`r_normal_cube/` (mesh + normal map), `skybox/` cubemap.
