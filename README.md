# CSE 410 Graphics Assignments

This repository contains two standalone C++ graphics assignments: a CPU ray tracer with an OpenGL preview and a software rasterizer that implements a minimal graphics pipeline. Each folder builds independently.

## Layout

- Ray tracing: [Ray_Tracing](Ray_Tracing/)
- Rasterization pipeline: [Resterization](Resterization/)
- Legacy/OpenGL demos: [openGl](openGl/) and [online](online/) (not described in detail here)

## Ray Tracing (OpenGL + offline tracer)

- Entry point: [Ray_Tracing/2005047_main.cpp](Ray_Tracing/2005047_main.cpp); geometry and shading in [Ray_Tracing/2005047_classes.h](Ray_Tracing/2005047_classes.h); camera controls in [Ray_Tracing/2005047_camera.h](Ray_Tracing/2005047_camera.h).
- Features: Phong lighting with ambient/diffuse/specular + mirror reflection (recursive), point and spot lights, objects (sphere, triangle, general quadric, checkerboard floor). Optional texture sampling for the floor via stb_image.
- Inputs: a `scene.txt` file placed inside `Ray_Tracing/` (sample not included). Format:
  1. `recursionLevel imageHeight` (image is square)
  2. `objectCount`
  3. Objects: each object starts with a type token (`sphere`, `triangle`, `general`) followed by its parameters, color (r g b in [0,1]), 4 coefficients (ambient, diffuse, specular, reflection), then `shine` exponent. A checkerboard floor (size 600, tile 20, coefficients 0.4 0.2 0.2 0.4) is auto-added.
  4. `pointLightCount`, then lines of `px py pz   r g b`
  5. `spotLightCount`, then lines of `px py pz   r g b   dx dy dz   cutoffAngle`
- Controls (window focused):
  - Capture to `Output_N.bmp`: `0`
  - Toggle floor texture use: `7`
  - Look: `1/2/3/4` (left/right/up/down)
  - Tilt: `5/6` (clockwise/anticlockwise)
  - Move: arrow keys (forward/back/left/right), `PageUp/PageDown` (up/down)
- Build (Windows, MinGW + freeglut):
  ```bash
  g++ Ray_Tracing/2005047_main.cpp -std=c++17 -lopengl32 -lglu32 -lfreeglut -o ray_tracer
  ```
  Linux equivalent: `g++ ... -lGL -lGLU -lglut`. Headers `bitmap_image.hpp` and `stb_image.h` are bundled; update the texture path in `init()` if you want a floor texture.

## Rasterization Pipeline (software)

- Entry point: [Resterization/2005047.cpp](Resterization/2005047.cpp); math helpers in [Resterization/mat.h](Resterization/mat.h) and [Resterization/point.h](Resterization/point.h).
- Pipeline: model transform with a matrix stack (supports `translate`, `scale`, `rotate`, `push`, `pop`), view transform from eye/look/up, perspective projection, clipping to a configurable view volume, and Z-buffered scanline fill. Random per-triangle colors are assigned during input.
- Inputs:
  - `scene.txt` (sample included in `Resterization/scene.txt`): camera eye/look/up, `fovY aspect near far`, then drawing commands (`triangle` with 3 vertices, transforms, `push`/`pop`, `end`).
  - `config.txt` (see `Resterization/config.txt`): `screen_width screen_height`, `left_limit`, `bottom_limit`, `z_front z_rear` for view volume and depth range.
- Outputs written beside the executable:
  - `stage1.txt`, `stage2.txt`, `stage3.txt`: vertex positions after model, view, and projection stages.
  - `z_buffer.txt`: visible depth values after scan conversion.
  - `output.bmp`: final color buffer (using `bitmap_image`).
- Build/run:
  ```bash
  g++ Resterization/2005047.cpp -std=c++17 -o rasterizer
  ./rasterizer
  ```

## Notes & Tips

- Keep `scene.txt` and `config.txt` next to each executable, or adjust the paths in code before building.
- For the ray tracer, ensure OpenGL/GLUT libraries are discoverable by your compiler/linker. On Windows, installing freeglut and adding its `include` and `lib` paths to your toolchain is typically required.
- The ray tracer uses recursion for mirror reflection: `recursionLevel` controls max depth; higher values are slower but capture more bounces.
- If the floor texture load fails, the checkerboard falls back to black/white; place a valid image and update the hard-coded path in `init()` to enable texturing.
- Generated BMPs are uncompressed; consider converting them to PNG if you need smaller artifacts for sharing.
