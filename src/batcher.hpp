#pragma once
#include <vector>
#include "tinygl/geometry.hpp"

namespace TinyGl {

class Batcher {
private:
  unsigned int m_VAO{};
  unsigned int m_VBO{};
  unsigned int m_EBO{};
  unsigned int m_maxVertecies{};
  unsigned int m_maxIndicies{};
  unsigned int m_quadCount{};
  std::vector<Vertex> vertecies;
  std::vector<unsigned int> indicies;

public:
  explicit Batcher(unsigned maxQuad, unsigned int maxIndicies);
  Batcher(const Batcher&) = delete;
  Batcher& operator=(const Batcher&) = delete;
  ~Batcher();
  void begin();
  void push(const std::vector<Vertex>& vert, const std::vector<unsigned int>& ind);
  void pushQuad(const std::array<Vertex, 4>& data);
  void pushTri(const std::array<Vertex,3>& data);
  void flush();
  void end();
  size_t flushCount{};
};

} // namespace TinyGl