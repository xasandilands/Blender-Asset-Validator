# Blender Asset Validator

A cross-format C++ command-line tool for validating 3D assets (`.obj`, `.fbx`, and `.blend`) against common game-engine and pipeline constraints. Built to catch geometry, transform, and rigging issues automatically before assets enter an engine.

## Features

- **Multi-format support:** Parses `.obj` files natively and `.fbx` files via [`ufbx`](https://github.com/ufbx/ufbx).
- **Headless Blender integration:** Exports `.blend` files directly via Blender's Python API (`bpy`) in background mode, using `--python-exit-code 1` to fail fast on script errors instead of validating stale files.
- **Configurable validation rules:**
  - Vertex and face count budgets
  - Missing UVs and normals
  - Non-triangulated faces (quads / n-gons)
  - Unapplied mesh scale (with epsilon tolerance and `FBX_SCALE_ALL` handling to avoid false positives from Blender's unit conversion)
  - Character bone count checks (`--character`)

## Structure

The codebase separates file loading from validation rules using a shared internal representation:

- **`include/` & `src/`**
  - `SceneData` / `MeshData` — format-agnostic scene and mesh structs
  - `IAssetLoader` — abstract loader interface
  - `ObjLoader` — custom `.obj` parser
  - `FbxLoader` — `.fbx` loader powered by `ufbx`
  - `Validator` — applies `ValidationConfig` thresholds and reports warnings/errors
  - `main.cpp` — CLI argument parsing, Blender export handoff, and loader dispatch
- **`scripts/`**
  - `export_fbx.py` — headless Blender FBX exporter (`bpy.ops.export_scene.fbx` with `apply_unit_scale=True` and `apply_scale_options="FBX_SCALE_ALL"`)
  - `export_obj.py` — headless Blender OBJ exporter
- **`external/`** — vendored `ufbx` (`ufbx.h`, `ufbx.c`)

## Requirements

- **C++ compiler** (MinGW/GCC or MSVC)
- **CMake**
- **Blender** (tested with Blender 5.0) added to your system `PATH` so `blender --version` works from the terminal

## How to Build

From the project root:

```powershell
cmake -B build
cmake --build build