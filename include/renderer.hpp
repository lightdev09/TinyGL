#pragma once
#include "shader.hpp"
#include "geometry.hpp"
#include <memory>
#include <array>
class Batcher;
class Vertex;
namespace TinyGl {
  class Shape;

using GLLoader = void *(*)(const char *); // wtf was i just learnt

class Renderer {
private:
  std::unique_ptr<Batcher> qBatcher;
  std::unique_ptr<Shader> default_shader;
  Geometry geo;
  Shader* custom_shader = nullptr;

public:
  Renderer(GLLoader loader, int width, int height);
  ~Renderer();
  void setViewport(int width, int height);
  void draw(const Shape& shape); 
  void draw(Geometry& geometry);
  void drawTri(const std::array<Vertex, 3>& data);
  void startDrawing();
  void endDrawing();
  void clear(float r, float g, float b, float a);
  //void setMaxQuadCount(unsigned int max);
  void setShader(Shader* shader);
};

} // namespace TinyGl