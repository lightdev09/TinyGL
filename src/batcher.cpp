#include "batcher.hpp"
#include <array>
#include "glad/glad.h"

Batcher::Batcher(unsigned maxQuad)
{
    m_maxQuad = maxQuad;
    vertecies.reserve(m_maxQuad*4);
    glGenVertexArrays(1,&m_VAO);
    glGenBuffers(1,&m_VBO);
    glGenBuffers(1,&m_EBO);
    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER,m_VBO);
    glBufferData(GL_ARRAY_BUFFER,m_maxQuad*4*sizeof(Vertex),nullptr,GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,m_EBO);
    std::vector<unsigned int>elemntBuffer;
    for (unsigned int i{}; i<m_maxQuad; i++) {
        unsigned int base = i*4;
        // tri 1
        elemntBuffer.push_back(base+0);
        elemntBuffer.push_back(base+1);
        elemntBuffer.push_back(base+3);
        //tri 2
        elemntBuffer.push_back(base+1);
        elemntBuffer.push_back(base+2);
        elemntBuffer.push_back(base+3);
    }
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int)* elemntBuffer.size() , elemntBuffer.data(),GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)0); // For now we are only taking the vertecies from layout = 0
    glEnableVertexAttribArray(0);
}
Batcher::~Batcher()
{
    glDeleteBuffers(1,&m_VBO);
    glDeleteBuffers(1,&m_EBO);
    glDeleteVertexArrays(1,&m_VAO);
}
void Batcher::flush()
{
    if (m_quadCount == 0) return;
    ++flushCount;
    glBindBuffer(GL_ARRAY_BUFFER,m_VBO);
    glBufferSubData(GL_ARRAY_BUFFER,0 , sizeof(Vertex)* vertecies.size(),vertecies.data());
    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES,m_quadCount*6, GL_UNSIGNED_INT,0);
    vertecies.clear();
    m_quadCount =0;

}
void Batcher::begin(){
    m_quadCount = 0;
    flushCount = 0;
    vertecies.clear();
}
void Batcher::end(){flush();}

void Batcher::push(const std::array<Vertex, 4>& data)
{
    if (m_quadCount >= m_maxQuad){flush();}
    vertecies.insert(vertecies.end(), data.begin(), data.end());
    m_quadCount++;
}