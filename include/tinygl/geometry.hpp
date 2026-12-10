#pragma once 
#include "glm/glm.hpp" // IWYU pragma: keep
#include <vector>


struct Vertex {
  glm::vec2 pos;
  glm::vec3 color;
  glm::vec2 tex_cord;
};

struct Geometry {
  std::vector<Vertex> vertecies;
  std::vector<unsigned int> indicies;
};