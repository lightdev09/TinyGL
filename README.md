<p align="center">
  <img src="assets/logo.png" alt="TinyGL Logo" width="420" />
</p>

<p align="center">
  <strong>A lightweight 2D renderer built with C++20 and OpenGL 3.3 Core.</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square" alt="C++20" />
  <img src="https://img.shields.io/badge/OpenGL-3.3%20Core-5586A4?style=flat-square" alt="OpenGL 3.3 Core" />
  <img src="https://img.shields.io/badge/CMake-3.20%2B-064F8C?style=flat-square" alt="CMake 3.20+" />
  <img src="https://img.shields.io/badge/vcpkg-manifest-2E8B57?style=flat-square" alt="vcpkg" />
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey?style=flat-square" alt="Platform" />
</p>

---

## Overview

TinyGL is a minimal, modular OpenGL 3.3 static renderer library. It provids you basic starting OpenGL boilerplate behind a small C++20 API. Easy to use, read and extend.

## Features
- Draw 2D quads with automatic batching
- The default shader provide some very basic functionality, You can also make your own
- Windowing-library agnostic (works with GLFW, SDL, or any OpenGL 3.3 Core context)


## Project Structure

```text
TinyGL/
├── assets/
│   └── logo.png
├── include/
│   ├── tinygl.hpp          # Public umbrella header
│   ├── renderer.hpp        # TinyGl::Renderer
│   ├── shader.hpp          # TinyGl::Shader
│   └── vertex.hpp          # Vertex struct
├── src/
│   ├── renderer.cpp
│   ├── batcher.hpp/.cpp    # Quad batcher (VAO/VBO/EBO)
│   ├── shader.cpp
│   └── gl_utils.hpp/.cpp   # Compilation/link checks & file I/O
├── examples/
│   └── triangle/           # Minimal GLFW + TinyGL example
├── tests/
│   └── batcher_test.cpp    # Headless batcher & flush-count tests
├── CMakeLists.txt
└── vcpkg.json
```

## Quick Usage

```cpp
#include "GLFW/glfw3.h"
#include "tinygl.hpp"
#include <array>

// After creating a GLFW window and making its OpenGL 3.3 Core context current:
TinyGl::Renderer renderer(
    reinterpret_cast<TinyGl::GLLoader>(glfwGetProcAddress),
    width, height);

std::array<Vertex, 4> quad = {{
    { 0.5f,  0.5f},
    { 0.5f, -0.5f},
    {-0.5f, -0.5f},
    {-0.5f,  0.5f}
}};

while (!glfwWindowShouldClose(window)) {
    renderer.clear(0.11f, 0.12f, 0.16f, 1.0f);
    renderer.startDrawing();
    renderer.drawQuad(quad);
    renderer.endDrawing();

    glfwSwapBuffers(window);
    glfwPollEvents();
}
```

## API Cheatsheet

```cpp
//----------------------------------------------------------------------------------
// Module: TinyGl::Renderer
//----------------------------------------------------------------------------------
Renderer(GLLoader loader, int width, int height);    // initialize OpenGL (GLAD), viewport, batcher, and default shader
~Renderer();                                         // release renderer resources

void setViewport(int width, int height);             // set OpenGL viewport dimensions
void clear(float r, float g, float b, float a);      // set clear color and clear color buffer

void startDrawing();                                 // begin a draw batch and bind the active shader
void drawQuad(std::array<Vertex, 4> quad);           // Queue a 4-vertex quad into the current batch
void endDrawing();                                   // flush and draws the current batch

void setShader(Shader* shader);                      // set your custom shader

//----------------------------------------------------------------------------------
// Module: TinyGl::Shader
//----------------------------------------------------------------------------------
Shader(const fs::path& vPath, const fs::path& fPath);                //load, compile, and link vertex + fragment shaders from disk
static std::unique_ptr<Shader> fromSource(const char* vSrc, const char* fSrc);         // compile and link shaders directly from in-memory GLSL strings
void use();                                                          // bind this shader program for subsequent draw calls

//----------------------------------------------------------------------------------
// Types
//----------------------------------------------------------------------------------
using GLLoader = void* (*)(const char*);             // OpenGL function loader signature (e.g. glfwGetProcAddress for GLFW )
struct Vertex { float x, y; };                       // 2D vertex position in NDC
```

## Building

### Prerequisites

- CMake 3.20+
- A C++20 compiler (MinGW-w64 GCC, MSVC, or Clang)
- [vcpkg](https://github.com/microsoft/vcpkg) with `VCPKG_ROOT` set (manifest installs `glfw3` and `glad` for OpenGL 3.3)

### Configure & Build

```powershell
cmake -S . -B build `
  -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake" `
  -DVCPKG_TARGET_TRIPLET=x64-mingw-static

cmake --build build
```

### Run the Example

```powershell
.\build\triangle.exe
```

### Run Tests

```powershell
.\build\batcher_test.exe
# or via CTest:
ctest --test-dir build --output-on-failure
```
