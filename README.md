# Real-Time Rendering — CS7GV3

Real-time graphics techniques implemented from scratch in modern **C++ / OpenGL 3.3 / GLSL**, for
the *Real-Time Rendering* module of my MSc in Computer Science at **Trinity College Dublin**.

Every assignment is built on a small hand-written rendering framework — camera, mesh/model loading
(Assimp), cubemap skybox, and a [Dear ImGui](https://github.com/ocornut/imgui) control panel — with
the technique itself living in the per-assignment **GLSL shaders**.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![OpenGL](https://img.shields.io/badge/OpenGL-3.3-5586A4?logo=opengl&logoColor=white)
![GLSL](https://img.shields.io/badge/GLSL-shaders-orange)
![Dear ImGui](https://img.shields.io/badge/UI-Dear%20ImGui-blue)

> ▶ **Click any thumbnail below to watch the demo on YouTube.**

## Assignments

| Demo | Assignment |
|:---:|:---|
| [![Reflectance Models](https://img.youtube.com/vi/Yds-0syBIPk/hqdefault.jpg)](https://youtu.be/Yds-0syBIPk) | **[01 · Reflectance Models](01-Reflectance-Models/)**<br>Diffuse & specular BRDFs on the Utah teapot: **Phong**, **Oren–Nayar** (rough-surface diffuse), and **Gooch** (non-photorealistic) shading, switchable at runtime. |
| [![Transmittance Effects](https://img.youtube.com/vi/hAwSCdc-S-8/hqdefault.jpg)](https://youtu.be/hAwSCdc-S-8) | **[02 · Transmittance Effects](02-Transmittance-Effects/)**<br>Environment-mapped **reflection, refraction, Schlick–Fresnel** reflection/refraction blending, and per-channel **chromatic dispersion** on glass-like surfaces. |
| [![Normal Mapping](https://img.youtube.com/vi/7km0BRzhIT0/hqdefault.jpg)](https://youtu.be/7km0BRzhIT0) | **[03 · Normal Mapping](03-Normal-Mapping/)**<br>Tangent-space **normal / bump mapping** reconstructed from a height field via finite differences and a **TBN** basis, with adjustable bump scale. |
| [![MIP Mapping](https://img.youtube.com/vi/W6UkTBf1Xc8/hqdefault.jpg)](https://youtu.be/W6UkTBf1Xc8) | **[04 · MIP Mapping](04-MIP-Mapping/)**<br>Texture minification filtering compared side by side — **nearest, bilinear, trilinear** mipmap modes — with a live **LOD-bias** control. |

## Shared framework

```
Camera / Mesh / Model / VAO / VBO / EBO   OpenGL abstractions
shaderClass / Texture                     shader + texture loading
Main.cpp                                   app loop + ImGui panel
*.vert / *.frag                            per-assignment shaders  ← the interesting bits
```
Third-party: [GLFW](https://www.glfw.org/), [GLAD](https://glad.dav1d.de/),
[GLM](https://github.com/g-truc/glm), [Assimp](https://github.com/assimp/assimp),
[stb_image](https://github.com/nothings/stb), [Dear ImGui](https://github.com/ocornut/imgui).

## Building

Each folder is a self-contained **Visual Studio 2022** solution (`.sln`). Open it, make sure the
include/lib paths point to GLFW / GLM / Assimp / GLAD (the module's shared `Libraries/` folder, or
vcpkg), and build **x64**. Large test textures/models and the demo captures are omitted to keep the
repo lean — the linked videos show each technique running.

---
*Yash Jain · MSc Computer Science, Trinity College Dublin · [github.com/yash-jain221](https://github.com/yash-jain221)*
