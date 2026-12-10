#pragma once
#include "shader.hpp"
#include "geometry.hpp"
#include <memory>
namespace TinyGl {
  class Batcher;
  class Shape;
  class Texture;
  struct Color;

using GLLoader = void *(*)(const char *);

class Renderer {
private:
  std::unique_ptr<Batcher> qBatcher;
  std::unique_ptr<Shader> default_shader;
  Geometry geo;
  Shader* custom_shader = nullptr;
  Texture* active = nullptr;
  std::unique_ptr<Texture> white_texture;
  glm::mat4 m_projection;

public:
  Renderer(GLLoader loader, int width, int height);
  ~Renderer();
  void setViewport(int width, int height);
  void draw(const Shape& shape); 
  void draw(Geometry& geometry);
  //void drawTri(const std::array<Vertex, 3>& data);
  void startDrawing();
  void endDrawing();
  void clear(Color color);
  //void setMaxQuadCount(unsigned int max);
  void setShader(Shader* shader);
};

} // namespace TinyGl