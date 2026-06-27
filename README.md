# GPUShaderToy

A C++/OpenGL GPU shader playground. The application loads 3D scenes from JSON descriptor files and renders them entirely through programmable GLSL shaders on the GPU, backed by a live Dear ImGui interface for switching shaders, adjusting point lights, and applying per-object geometric transformations in real time.

## Features

All features below are verified from `src/` source files and `resources/GPUshaders/` GLSL shaders.

- **Per-object geometric transformations** — each object carries its own model matrix (translation and rotation) uploaded as a `modelMatrix` uniform; both global scene transforms and per-object transforms are supported.
- **Material shader** — uploads Phong material properties (Ka, Kd, Ks, shininess, opacity) as uniforms to the GPU. Source: `vertex_material.glsl` / `fragment_material.glsl`.
- **Normal shader** — visualises interpolated surface normals as per-fragment colours. Source: `vertex_normal.glsl` / `fragment_normal.glsl`.
- **Point lights passed to the GPU** — global ambient light and an array of up to 8 `PointLight` structs (Ia, Id, Is, position, attenuation coefficients a/b/c, enabled flag) are uploaded as uniforms to every lighting shader. Source: `src/Scene/GPULights/`.
- **Phong (Blinn-Phong) shader** — per-fragment lighting computed in the fragment stage using the halfway vector H = normalize(L + V). Source: `vertex_phong.glsl` / `fragment_phong.glsl`.
- **Gouraud shading** — Blinn-Phong lighting computed in the vertex stage and interpolated across fragments. Source: `vshader_gouraud.glsl` / `fragment_gouraud.glsl`.
- **Toon / Cel shading** — diffuse intensity is quantised into four bands (0.15 / 0.45 / 0.75 / 1.0) based on NdotL thresholds. Source: `vshader_toon.glsl` / `fragment_toon.glsl`.
- **Silhouette emphasis** — implemented inside the toon fragment shader as `silhouette = clamp(1.0 - NdotV, 0.0, 1.0)` multiplied with the toon factor, darkening grazing-angle fragments. Source: `fragment_toon.glsl`.
- **Textures with Phong lighting** — texture colour blended with the material diffuse (75%/25%) and fed into the full Blinn-Phong pipeline. Source: `vshader_texphong.glsl` / `fshader_texphong.glsl`. The lab report also records indirect texture mapping as completed.

## Requirements

### System packages

Install via your OS package manager (Homebrew on macOS, apt/dnf on Linux):

| Package                 | CMake find name |
| ----------------------- | --------------- |
| OpenGL (GLVND)          | `OpenGL`        |
| GLEW                    | `GLEW`          |
| GLFW 3                  | `glfw3`         |
| nlohmann/json >= 3.11.3 | `nlohmann_json` |
| CMake >= 3.10           | —               |
| C++17 compiler          | —               |

### Bundled inside `external/`

- Dear ImGui (with GLFW and OpenGL 3 backends)
- ImGuiFileDialog (with stb)
- GLM

## Build

```bash
cmake -S . -B build
cmake --build build
```

The binary is written to `build/P2-GPUShaderToy`. Scene JSON files, 3D models, textures, and GLSL shaders are loaded at runtime from the `resources/` directory; its absolute path is compiled in via the `RESOURCES_DIR` preprocessor definition.

## Run

```bash
./build/P2-GPUShaderToy
```

Or load a specific scene on start:

```bash
./build/P2-GPUShaderToy --scene resources/scenes/example.json
```

## Test Bench

`test/test_rendering.py` drives the binary against 13 reference scenes in `test/scenes/`, compares each rendered output pixel-by-pixel against `test/reference/`, and generates an HTML report (`test/result/report.html`) with a side-by-side mosaic (result / expected / diff) for every scene.

> Note: the automated comparisons do not pass under the default `--tolerance 0` setting. However, the rendered images match the reference images visually, and the course instructor confirmed results are accepted as correct.

### Python setup (run once, from inside `test/`)

```bash
python3 -m venv .venv
source .venv/bin/activate      # Windows: .venv\Scripts\activate
pip install -r requirements.txt   # installs jinja2 and pillow
```

### Run all tests

```bash
python3 test_rendering.py \
  --scenes-folder scenes \
  --expected-folder reference \
  --out-folder result \
  --bin ../build/P2-GPUShaderToy
```

Optionally add `--tolerance 2` to allow a small per-channel pixel difference.

Open `test/result/report.html` in a browser to view the visual summary. Per-scene JSON metrics are written to `test/result/*_result.json`.

### Single-scene binary flags

```bash
./build/P2-GPUShaderToy \
  --scene       test/scenes/1cub.json \
  --reference   test/reference/1cub.png \
  --out         test/result/1cub_result.png \
  --diff-out    test/result/1cub_diff.png \
  --json-out    test/result/1cub_result.json \
  --tolerance   0
```

Available flags: `--scene`, `--reference`, `--out`, `--diff-out`, `--json-out`, `--tolerance`, `--with-gui`, `-h`/`--help`.
Note: `--tolerance`, `--diff-out`, and `--json-out` require `--reference`. `--with-gui` cannot be combined with `--reference`.

## Authors

Adria Suarez Batllori ([@HadriX5](https://github.com/HadriX5)) and Alejandro Garbiras Orozco ([@AlejandroGarbirasOrozco](https://github.com/AlejandroGarbirasOrozco)).

## Report

Full report & results: [INFORME.md](./INFORME.md)
