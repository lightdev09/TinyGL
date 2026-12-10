#include "tinygl/renderer.hpp"
#include "batcher.hpp"
#include "glad/glad.h"
#include "glm/gtc/matrix_transform.hpp" // IWYU pragma: keep
#include "tinygl/shapes.hpp"
#include "tinygl/texture.hpp"
#include <stdexcept>

namespace TinyGl {

namespace {

constexpr const char *DEFAULT_VERT_SHADER = R"glsl(
#version 330 core
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec2 atexCord;

out vec3 colorValue;
out vec2 TexCord;
uniform mat4 projection;

void main()
{
    gl_Position = projection * vec4(aPos.x, aPos.y, 0.0, 1.0);
    colorValue = aColor;
    TexCord = atexCord;
}
)glsl";

constexpr const char *DEFAULT_FRAG_SHADER = R"glsl(
#version 330 core
out vec4 FragColor;
in vec3 colorValue;
in vec2 TexCord;

uniform sampler2D uTexture;

void main()
{
    FragColor = texture(uTexture, TexCord) * vec4(colorValue, 1.0);
}
)glsl";

} // namespace

Renderer::Renderer(GLLoader loader, int width, int height) {
  if (!gladLoadGLLoader(loader)) {
    throw std::runtime_error(
        "[Renderer::Error]: Unable to initialize glad\n"); // throw when Error class is ready
  } // (GLADloadproc) is a mf cast of a pointer to a function
  qBatcher = std::make_unique<Batcher>(1000*4,1000*6);
  default_shader = Shader::fromSource(DEFAULT_VERT_SHADER, DEFAULT_FRAG_SHADER);
  default_shader->use();
  default_shader->setInt("uTexture", 0);
  white_texture = Texture::createWhite();
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  setViewport(width, height);
}
Renderer::~Renderer() = default;
void Renderer::setViewport(int width, int height) {
  qBatcher->flush();
  glViewport(0, 0, width, height);
  m_projection = glm::ortho(0.0f, static_cast<float>(width),static_cast<float>(height), 0.0f, -1.0f, 1.0f);
  if (!custom_shader) {
    default_shader->use();
    default_shader->setMat4("projection", m_projection);
  } else {
    custom_shader->use();
    custom_shader->setMat4("projection", m_projection);
  }
}
void Renderer::draw(Geometry &geometry)
{
  qBatcher->push(geometry.vertecies, geometry.indicies);
}
void Renderer::draw(const Shape& shape) 
{ 
   shape.getGeometry(geo);
   if (active != shape.getTexture()) {
    qBatcher->flush();
    active = shape.getTexture();
    if (active) {
      active->bind();
    } else {
      white_texture->bind();
    }
   }
  draw(geo);
}
void Renderer::startDrawing() {
  qBatcher->begin();
  active = nullptr;
  white_texture->bind();
  if (!custom_shader) {
    default_shader->use();
  } else {
    custom_shader->use();
  }
}

// void Renderer::drawTri(const std::array<Vertex, 3> &data){
//   qBatcher->pushTri(data);
// }

void Renderer::endDrawing() { qBatcher->end(); }
void Renderer::setShader(Shader *shader) {
  qBatcher->flush();
  custom_shader = shader;
  if (custom_shader) {
    custom_shader->setMat4("projection", m_projection);
  } else {
    default_shader->setMat4("projection", m_projection);
  }
}

void Renderer::clear(Color color) {
  glm::vec3 c = color.normalize();
  glClearColor(c.x,c.y,c.z, 1);
  glClear(GL_COLOR_BUFFER_BIT);
}

} // namespace TinyGl