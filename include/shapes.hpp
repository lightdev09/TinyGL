#pragma once
#include "glm/glm.hpp" // IWYU pragma: keep
#include "color.hpp"

namespace TinyGl {
class Shape {
public:
  glm::vec2 position;
  Color color = Color::White;

protected:
  Shape(glm::vec2 pos, Color color) : position(pos), color(color) {}
  ~Shape() = default;
};

class Rectangle : public Shape {

public:
  float width{}, height{};
  Rectangle(glm::vec2 pos, float w, float h, glm::vec3 color);
};

}; // namespace TinyGl