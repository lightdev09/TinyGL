#pragma once 
#include "vertex.hpp"
#include <vector>

struct Geometry {
  std::vector<Vertex> vertecies;
  std::vector<unsigned int> indicies;
};