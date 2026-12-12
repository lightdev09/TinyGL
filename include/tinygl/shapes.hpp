#pragma once
#include "color.hpp"
#include "glm/glm.hpp" // IWYU pragma: keep
#include "texture.hpp"
#include "geometry.hpp"

namespace TinyGl {
class Shape {

  
  protected:
  Texture *tex = nullptr;
  glm::vec2 position;
  Color color;
  Shape(glm::vec2 pos, Color color = Color::White) : position(pos), color(color) {}
public:
  virtual ~Shape() = default;
  virtual void getGeometry(Geometry& geometry) const = 0;
  void setColor(Color newcolor);
  void setTexture(Texture& newtexture);
  Texture* getTexture()const;
  glm::vec2 getPosition()const {return position;}
  void setPosition(glm::vec2 pos){position = pos;}
  Color getColor()const {return color;}

};

class Triangle : public Shape {
public:
  glm::vec2 p2{}, p3{};
  Triangle(glm::vec2 p1, glm::vec2 p2, glm::vec2 p3, Color color = Color::White) : Shape(p1, color), p2(p2), p3(p3) {}
  void getGeometry(Geometry &geometry) const override;
};
class Rectangle : public Shape {

public:
  Rectangle(glm::vec2 pos, int w, int h, Color color) : Shape(pos, color), width(w), height(h) {}
  float width{}, height{};
  Rectangle(glm::vec2 pos, float w, float h, glm::vec3 color);
  virtual void getGeometry(Geometry& geometry) const override;
};

} // namespace TinyGl