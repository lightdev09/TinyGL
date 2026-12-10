#include "batcher.hpp"
#include "glad/glad.h"
#include <array>
#include <cstddef>

namespace TinyGl {

Batcher::Batcher(unsigned maxVertecies, unsigned int maxIndicies) {
  m_maxVertecies = maxVertecies;
  m_maxIndicies = maxIndicies;
  vertecies.reserve(m_maxVertecies);
  indicies.reserve(maxIndicies);
  glGenVertexArrays(1, &m_VAO);
  glGenBuffers(1, &m_VBO);
  glGenBuffers(1, &m_EBO);
  glBindVertexArray(m_VAO);
  glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
  glBufferData(GL_ARRAY_BUFFER, m_maxVertecies * sizeof(Vertex), nullptr,
               GL_DYNAMIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);

  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * maxIndicies,
               nullptr, GL_DYNAMIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)0); // For now we are only taking the vertecies from layout = 0
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)(offsetof(Vertex, color)));
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)(offsetof(Vertex, tex_cord)));
  
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1); // color
  glEnableVertexAttribArray(2); // tex_cord
}
Batcher::~Batcher() {
  glDeleteBuffers(1, &m_VBO);
  glDeleteBuffers(1, &m_EBO);
  glDeleteVertexArrays(1, &m_VAO);
}
void Batcher::flush() {
  if (vertecies.size() == 0 || indicies.size() == 0)
    return;
  ++flushCount;
  glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(Vertex) * vertecies.size(),vertecies.data());
  glBindVertexArray(m_VAO);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,m_EBO);
  glBufferSubData(GL_ELEMENT_ARRAY_BUFFER,0,sizeof(unsigned int)* indicies.size(), indicies.data());
  glDrawElements(GL_TRIANGLES, indicies.size(), GL_UNSIGNED_INT, 0);
  vertecies.clear();
  indicies.clear();
}
void Batcher::begin() {
  flushCount = 0;
  vertecies.clear();
  indicies.clear();
}
void Batcher::end() { flush(); }
void Batcher::push(const std::vector<Vertex> &vert, const std::vector<unsigned int> &ind)
{
  if (vertecies.size() + vert.size() > m_maxVertecies || indicies.size() + ind.size() > m_maxIndicies) {
    flush();
    
  }
  unsigned int base = vertecies.size();
  vertecies.insert(vertecies.end(), vert.begin(), vert.end());
  for (auto idx : ind) {
    indicies.push_back(base + idx);
  }
}
void Batcher::pushQuad(const std::array<Vertex, 4> &data) {
  unsigned int vCount = 4;
  unsigned int iCount =6;
  if (vertecies.size() + vCount > m_maxVertecies || indicies.size() + iCount > m_maxIndicies) {
    flush();
  }
  unsigned int base = vertecies.size() ;
  vertecies.insert(vertecies.end(), data.begin(), data.end());
  // tri 1
  indicies.push_back(base + 0);
  indicies.push_back(base + 1);
  indicies.push_back(base + 3);
  // tri 2
  indicies.push_back(base + 1);
  indicies.push_back(base + 2);
  indicies.push_back(base + 3);
}


void Batcher::pushTri(const std::array<Vertex, 3> &data) {
  unsigned int vCount = 3;
  unsigned int iCount =3;
  if (vertecies.size() + vCount > m_maxVertecies || indicies.size() + iCount > m_maxIndicies) {
    flush();
  }
  unsigned int base = vertecies.size() ;
  vertecies.insert(vertecies.end(), data.begin(), data.end());
  // tri 1
  indicies.push_back(base + 0);
  indicies.push_back(base + 1);
  indicies.push_back(base + 2);
}

} // namespace TinyGl
