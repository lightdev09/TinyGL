#include "renderer.hpp"
#include "batcher.hpp"
#include "glad/glad.h"
#include <stdexcept>

namespace TinyGl {

Renderer::Renderer(GLLoader loader, int width, int height) {
  if (!gladLoadGLLoader(loader)) {
    throw std::runtime_error(
        "[Renderer::Error]: Unable to initialize glad\n"); // throw when Error
                                                           // class is ready
  } // (GLADloadproc) is a mf cast of a pointer to a function
  setViewport(width, height);
  qBatcher = std::make_unique<Batcher>(1000);
  default_shader = std::make_unique<Shader>(
      "../examples/triangle/res/shaders/vertex.vert",
      "../examples/triangle/res/shaders/fragment.frag");
}
Renderer::~Renderer() = default; // i hate you cpp
void Renderer::setViewport(int width, int height) {
  glViewport(0, 0, width, height);
}
void Renderer::drawQuad(std::array<Vertex, 4> quad) { qBatcher->push(quad); }
void Renderer::startDrawing() {
  qBatcher->begin();
    if (!custom_shader) {
    default_shader->use();
  } else {

    custom_shader->use();
  }
}
void Renderer::endDrawing() { qBatcher->end(); }
void Renderer::setShader(Shader *shader) {
  qBatcher->flush();
  custom_shader = shader;
  custom_shader->use();
}

void Renderer::clear(float r, float g, float b, float a)
{
    glClearColor(r,g,b,a);
    glClear(GL_COLOR_BUFFER_BIT);
}

}