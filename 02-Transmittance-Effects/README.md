# 02 · Transmittance Effects

Environment-mapped **transmittance** on glass-like surfaces — reflection, refraction, Fresnel
blending, and chromatic dispersion — rendered against a cubemap skybox. Part of
[Real-Time Rendering (CS7GV3)](../).

[![Watch the demo](https://img.youtube.com/vi/hAwSCdc-S-8/hqdefault.jpg)](https://youtu.be/hAwSCdc-S-8)

## Techniques
A single shader (`transmission.frag`) with four runtime modes:
0. **Reflection** — sample the cubemap along the reflected view vector.
1. **Refraction** — sample along the refracted vector for a chosen index of refraction (IOR).
2. **Fresnel** — blend reflection and refraction by a **Schlick** Fresnel term, so grazing angles
   become mirror-like and head-on angles stay transparent (real glass behaviour).
3. **Chromatic dispersion** — refract R/G/B with slightly different IORs to split light into colour
   fringes, like a prism.

## Shader highlight — Fresnel + dispersion (`transmission.frag`)
```glsl
float fresnelSchlick(vec3 I, vec3 N, float F0) {
    return F0 + (1.0 - F0) * pow(1.0 - max(dot(-I, N), 0.0), 5.0);
}
...
// Mode 3 — per-channel IOR gives chromatic dispersion
refractedColor.r = texture(skybox, refract(I, N, etaR)).r;
refractedColor.g = texture(skybox, refract(I, N, etaG)).g;
refractedColor.b = texture(skybox, refract(I, N, etaB)).b;
float F = fresnelSchlick(I, N, chromaticF0);
vec3  color = mix(refractedColor, reflected, F);
```

## Controls
ImGui to select mode (reflection / refraction / Fresnel / dispersion), set the IOR(s) and Fresnel
`F0`, and pick the mesh (sphere / torus / teapot). Mouse + `WASD` fly-camera.

## Files
`transmission.frag` (main effect) · `sphere_fresnel.frag`, `sphere_refract.frag`, `skybox.*`
(shaders) · `skybox/` cubemap · `sphere.obj`, `Torus.obj`, `utah_teapot.obj` (geometry).
