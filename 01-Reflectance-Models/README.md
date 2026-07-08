# 01 · Reflectance Models

Comparing diffuse and specular **reflectance models** on the Utah teapot, switchable live through an
ImGui panel. Part of [Real-Time Rendering (CS7GV3)](../).

[![Watch the demo](https://img.youtube.com/vi/Yds-0syBIPk/hqdefault.jpg)](https://youtu.be/Yds-0syBIPk)

## Techniques
- **Phong** — classic ambient + Lambertian diffuse + specular highlight (`phong.frag`).
- **Oren–Nayar** — physically-based diffuse for *rough* surfaces, modelling microfacet
  inter-reflection so matte materials (clay, concrete) keep their brightness at grazing angles
  instead of falling off like Lambert. Roughness `σ` is adjustable (`oren_nayar.frag`).
- **Gooch** — non-photorealistic *cool-to-warm* tone shading used in technical illustration
  (`gooch.frag`).

## Shader highlight — Oren–Nayar (`oren_nayar.frag`)
```glsl
float A = 1.0 - (sigma2 / (2.0 * (sigma2 + 0.33)));   // roughness-dependent brightness
float B = 0.45 * sigma2 / (sigma2 + 0.09);

float alpha = max(acos(NL), acos(NV));                 // steeper of the two angles
float beta  = min(acos(NL), acos(NV));                 // shallower angle

vec3  Lproj = normalize(L - N * NL);                   // project L, V onto tangent plane
vec3  Vproj = normalize(V - N * NV);
float gamma = max(dot(Lproj, Vproj), 0.0);

float orenNayar = NL * (A + B * gamma * sin(alpha) * tan(beta));
```

## Controls
ImGui panel to switch model (Phong / Oren–Nayar / Gooch), tune roughness `σ` and ambient strength,
and move the light. Mouse + `WASD` fly-camera.

## Files
`Main.cpp` (app + UI) · `phong.frag`, `oren_nayar.frag`, `gooch.frag`, `teapot.vert` (shaders) ·
`Camera/Mesh/Model/Texture/*` (framework) · `utah_teapot.obj` (geometry).
