#include "renderer.hpp"
#include "batcher.hpp"
#include "glad/glad.h"
#include "glm/gtc/matrix_transform.hpp" // IWYU pragma: keep
#include "shapes.hpp"
#include <stdexcept>

namespace TinyGl {

namespace {

constexpr const char *DEFAULT_VERT_SHADER = R"glsl(
#version 330 core
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec3 aColor;

out vec3 colorValue;
uniform mat4 projection;

void main()
{
    gl_Position = projection * vec4(aPos.x, aPos.y, 0.0, 1.0);
    colorValue = aColor;
}
)glsl";

constexpr const char *DEFAULT_FRAG_SHADER = R"glsl(
#version 330 core
out vec4 FragColor;
in vec3 colorValue;

void main()
{
    FragColor = vec4(colorValue, 1.0);
}
)glsl";

} // namespace

Renderer::Renderer(GLLoader loader, int width, int height) {
  if (!gladLoadGLLoader(loader)) {
    throw std::runtime_error(
        "[Renderer::Error]: Unable to initialize glad\n"); // throw when Error
                                                           // class is ready
  } // (GLADloadproc) is a mf cast of a pointer to a function
  qBatcher = std::make_unique<Batcher>(1000,1000);
  default_shader = Shader::fromSource(DEFAULT_VERT_SHADER, DEFAULT_FRAG_SHADER);
  setViewport(width, height);
}
Renderer::~Renderer() = default; 
void Renderer::setViewport(int width, int height) {
  glViewport(0, 0, width, height);
  glm::mat4 projection_mat = glm::ortho(0.0f, static_cast<float>(width),static_cast<float>(height), 0.0f, -1.0f, 1.0f);
  default_shader->use();
  default_shader->setMat4("projection", projection_mat);
}
void Renderer::draw(Geometry &geometry)
{
  qBatcher->push(geometry.vertecies, geometry.indicies);
  geometry.vertecies.clear();
  geometry.indicies.clear();
}
void Renderer::draw(const Shape& shape) 
{ 
   shape.getGeometry(geo);
  draw(geo);
}
void Renderer::startDrawing() {
  qBatcher->begin();
  if (!custom_shader) {
    default_shader->use();
  } else {

    custom_shader->use();
  }
}

void Renderer::drawTri(const std::array<Vertex, 3> &data){
  qBatcher->pushTri(data);
}

void Renderer::endDrawing() { qBatcher->end(); }
void Renderer::setShader(Shader *shader) {
  qBatcher->flush();
  custom_shader = shader;
  if (custom_shader) {
    custom_shader->use();
  } else {
    default_shader->use();
  }
}

void Renderer::clear(float r, float g, float b, float a) {
  glClearColor(r, g, b, a);
  glClear(GL_COLOR_BUFFER_BIT);
}

} // namespace TinyGl