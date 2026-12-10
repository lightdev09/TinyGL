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

<p align="center">
  <img src="assets/handcoded.svg" alt="100% authentic hand coded Bugs Project" />
</p>

---

## Overview

TinyGL is a minimal, modular OpenGL 3.3 static renderer library. It provides basic starting OpenGL boilerplate behind a small C++20 API that is easy to use, read, and extend.

## Features

- A dynamic batcher
- Some basic shapes like, Rectangle and triangle 
- The default shader provides basic colored and textured rendering; you can also plug in your own custom shaders
- Windowing-library agnostic (works with GLFW, SDL, or any OpenGL 3.3 Core context)

## Project Structure

```text
TinyGL/
├── assets/
│   ├── logo.png
│   └── handcoded.svg
├── include/
│   └── tinygl/
│       ├── tinygl.hpp      # Public umbrella header
│       ├── renderer.hpp   # TinyGl::Renderer
│       ├── shader.hpp     # TinyGl::Shader
│       ├── shapes.hpp
│       ├── texture.hpp
│       ├── color.hpp
│       └── geometry.hpp
├── src/
│   ├── renderer.cpp
│   ├── batcher.hpp/.cpp    # Dynamic vertex/index batcher (VAO/VBO/EBO)
│   ├── shader.cpp
│   └── gl_utils.hpp/.cpp   # Compilation/link checks & file I/O
├── examples/
│   ├── triangle/           # Colored triangle example
│   └── quad/               # Colored quad example
├── CMakeLists.txt
└── vcpkg.json
```

## Quick Usage

```cpp
#include "GLFW/glfw3.h"
#include <tinygl/tinygl.hpp>

// After creating a GLFW or whatever window you are using and making its OpenGL 3.3 Core context current:
TinyGl::Renderer renderer(reinterpret_cast<TinyGl::GLLoader>(glfwGetProcAddress),fbWidth, fbHeight);

TinyGl::Texture crate("res/crate.png");

TinyGl::Rectangle rect({100.0f, 100.0f}, 240, 200, TinyGl::Color::White);
rect.setTexture(crate);

TinyGl::Triangle triangle({580.0f, 100.0f}, {700.0f, 300.0f}, {460.0f, 300.0f}, TinyGl::Color::Teal);

while (!glfwWindowShouldClose(window)) {
    renderer.clear(TinyGl::Color::Grey);
    renderer.startDrawing();
    renderer.draw(rect);
    renderer.draw(triangle);
    renderer.endDrawing();

    glfwSwapBuffers(window);
    glfwPollEvents();
}
```
## Creating Custom Shapes: 

If you want to make your custom shapes you can inherit from tha Base Shape class. Shape class provides you basic functionalities like Position,Colors and Textures.

#### Example: 
```cpp
#include <tinygl/tinygl.hpp>

class YourBetterShape : public TinyGl::Shape {
  public:

    // ----- members if you need -------
  void getGeometry(TinyGl::Geometry& geometry) const override 
  { /*
    ------------- You just have to override this func of however you want your vertecies and indicies to appear -----------------
  */
  }
}
  ```

## I don't wanna use your Shapes at all: 
  Well thats a intresting choice but you totally can do that, TinyGl only needs Geometry information inorder to draw something as long as your shape provide that you are good. A geometry is made like this 

  ```cpp
  struct Geometry {
  std::vector<Vertex> vertecies;
  std::vector<unsigned int> indicies;
}; 
```
just provide your shape's geometry information in this manner.

## Custom Shaders

When binding your own shader via `renderer.setShader(&myShader)`, TinyGL expects the following vertex attributes and projection uniform:

- `layout (location = 0) in vec2 aPos;` — vertecies position (top-left origin)
- `layout (location = 1) in vec3 aColor;` — color (`0.0` to `1.0`)
- `layout (location = 2) in vec2 aTexCoord;` — texture coordinates
- `uniform mat4 projection;` — projection matrix, automatically uploaded by `Renderer` on `setShader()` and `setViewport()` 
(Please remember to have these )


## API Cheatsheet

```cpp
//----------------------------------------------------------------------------------
// Module: TinyGl::Renderer
//----------------------------------------------------------------------------------
Renderer(GLLoader loader, int width, int height);            // initialize GLAD, blending, batcher, viewport, and default shader
~Renderer();                                                 // release renderer resources

void setViewport(int width, int height);                     // flush batch, update OpenGL viewport and orthographic projection
void clear(TinyGl::Color color);                             // clear the color buffer with the given color

void startDrawing();                                         // begin a draw batch and bind active shader / default white texture
void draw(const Shape& shape);                               // draw a Shape 
void draw(Geometry& geometry);                               // push raw Geometry into the current batch
void endDrawing();                                           // flush and draw the current batch

void setShader(Shader* shader);                              // bind a custom shader 

//----------------------------------------------------------------------------------
// Module: TinyGl::Shader
//----------------------------------------------------------------------------------
Shader(const fs::path& vPath, const fs::path& fPath);                           // load, compile, and link vertex + fragment shaders from disk
static std::unique_ptr<Shader> fromSource(const char* vSrc, const char* fSrc);  // compile and link shaders directly from source strings
void use();                                                                     // activate this shader program
void setMat4(const char* name, const glm::mat4& matrix);                        // upload a mat4 uniform
void setInt(const char* name, const int val);                                   // upload an int uniform

//----------------------------------------------------------------------------------
// Module: TinyGl::Texture
//----------------------------------------------------------------------------------
Texture(const std::filesystem::path& imagePath);             // load a texture from an image file
static std::unique_ptr<Texture> createWhite();               // create a white texture 
bool bind();                                                 // bind to texture unit 0; returns false if invalid
void setFilterMode(TextureFilter min_filter, TextureFilter mag_filter);
void setWrapMode(TextureWrap wrap_s, TextureWrap wrap_t);

enum class TextureFilter {
    Nearest, Linear, NearestMipmapNearest, LinearMipmapNearest,
    NearestMipmapLinear, LinearMipmapLinear
};
enum class TextureWrap { Repeat, MirroredRepeat, ClampToEdge, ClampToBorder };

//----------------------------------------------------------------------------------
// Module: TinyGl::Color
//----------------------------------------------------------------------------------
Color(uint8_t r, uint8_t g, uint8_t b);                      // construct from RGB 
Color(const std::string& hex);                               // construct from hex code
static Color toRGB(const std::string hex);                   // convert hex into RGB
glm::vec3 normalize() const;                                 // return normalize RGB color

// Some Color Presets: Red, Green, Blue, Yellow, Black, White, Grey, Cyan, Magenta, Orange, Purple, Pink, Teal

//----------------------------------------------------------------------------------
// Module: TinyGl::Shape
//----------------------------------------------------------------------------------
virtual void getGeometry(Geometry& geometry) const = 0;      // get Shape Geometry
void setColor(TinyGl::Color newcolor);
void setTexture(TinyGl::Texture& newtexture);                // set shape texture (remember shape holds a non ownning pointer)
TinyGl::Texture* getTexture() const;

//----------------------------------------------------------------------------------
// Module: TinyGl::Rectangle
//----------------------------------------------------------------------------------
Rectangle(glm::vec2 pos, int width, int height, TinyGl::Color color);
Rectangle(glm::vec2 pos, float width, float height, glm::vec3 color);

//----------------------------------------------------------------------------------
// Module: TinyGl::Triangle
//----------------------------------------------------------------------------------
Triangle(glm::vec2 p1, glm::vec2 p2, glm::vec2 p3, TinyGl::Color color = TinyGl::Color::White);

//----------------------------------------------------------------------------------
// Types
//----------------------------------------------------------------------------------
using GLLoader = void* (*)(const char*);                     // OpenGL loader signature (e.g. glfwGetProcAddress for GLFW)
struct Vertex   { glm::vec2 pos; glm::vec3 color; glm::vec2 tex_cord; };
struct Geometry { std::vector<Vertex> vertecies; std::vector<unsigned int> indicies; };
``` 

## Building

### Prerequisites

- CMake 3.20+
- A C++20 compiler (MinGW-w64 GCC, MSVC, or Clang)
- OpenGL development libraries

### Configure & Build

GLFW, GLM, GLAD, and stb_image are included in the repository. CMake builds TinyGL as a static library and builds the examples by default.

```sh
cmake -S . -B build -DTINYGL_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

### Run the Examples

With single-configuration generators (such as MinGW Makefiles or Ninja), executables are in `build/`. With Visual Studio, they are in `build/Release/`.

```powershell
.\build\triangle.exe
.\build\quad.exe
.\build\textures.exe
```
