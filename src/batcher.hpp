#pragma once
#include <vector>
struct Vertex {
  float x, y;
};

class Batcher {
private:
  unsigned int m_VAO{};
  unsigned int m_VBO{};
  unsigned int m_EBO{};
  unsigned int m_maxQuad{};
  unsigned int m_quadCount{};
  std::vector<Vertex> vertecies;

public:
  explicit Batcher(unsigned maxQuad);
  ~Batcher();
  void begin();
  void push(const std::array<Vertex, 4>& data);
  void flush();
  void end();
  size_t flushCount{};
};