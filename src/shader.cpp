#include "tinygl/shader.hpp"
#include "gl_utils.hpp"
#include "glad/glad.h"
#include <iostream>
#include <string>
#include "glm/gtc/type_ptr.hpp" // IWYU pragma: keep
namespace TinyGl {

Shader::Shader(const fs::path &vShaderPath, const fs::path &fShaderPath) {
  std::string vString = readfile(vShaderPath);
  if (vString.empty())
    return;

  std::string fString = readfile(fShaderPath);
  if (fString.empty())
    return;

  buildFromSource(vString.c_str(), fString.c_str());
}

std::unique_ptr<Shader> Shader::fromSource(const char *vSource,
                                           const char *fSource) {
  auto shader = std::unique_ptr<Shader>(new Shader());
  shader->buildFromSource(vSource, fSource);
  return shader;
}

void Shader::buildFromSource(const char *vSource, const char *fSource) {
  if (!vSource || !fSource)
    return;

  unsigned int vertexShader = compile(vSource, GL_VERTEX_SHADER);
  if (!vertexShader)
    return;

  unsigned int fragmentShader = compile(fSource, GL_FRAGMENT_SHADER);
  if (!fragmentShader) {
    glDeleteShader(vertexShader);
    return;
  }

  if (!link(vertexShader, fragmentShader)) {
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    return;
  }

  std::cout << "[Shader::Success]: Shader Program Linked succesfully\n";
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);
}

unsigned int Shader::compile(const char *source, const unsigned int shadertype) {
  unsigned int shader = glCreateShader(shadertype);
  glShaderSource(shader, 1, &source, nullptr);
  glCompileShader(shader);
  if (!checkCompilation(shader)) {
    glDeleteShader(shader);
    return 0;
  }
  std::cout << "[Shader::Success]: Shader Compiled Succesfully\n";
  return shader;
}

bool Shader::link(const unsigned int vshaderID, const unsigned int fshaderID) {
  shaderProgram = glCreateProgram();
  glAttachShader(shaderProgram, vshaderID);
  glAttachShader(shaderProgram, fshaderID);
  glLinkProgram(shaderProgram);

  if (!checkLink(shaderProgram)) {
    glDeleteProgram(shaderProgram);
    shaderProgram = 0;
    return false;
  }
  return true;
}

void Shader::use() {
  if (!shaderProgram) {
    std::cerr << "[Shader::error]: No program to use\n";
    return;
  }
  glUseProgram(shaderProgram);
}

void Shader::setMat4(const char *name, const glm::mat4 &matrix)
{
  use();
  int loc = glGetUniformLocation(shaderProgram, name);
  if (loc == -1) {
    std::cerr<<"[Shader::Error]: Unable to find uniform location as "<< name << "\n";
    return;
  }
  glUniformMatrix4fv(loc,1,GL_FALSE,glm::value_ptr(matrix));
}

void Shader::setInt(const char *name, const int val)
{
  use();
  int loc = glGetUniformLocation(shaderProgram,name);
  if (loc == -1) {
    std::cerr<<"[Shader::Error]: Unable to find uniform location as "<< name << "\n";
    return;
  }
  glUniform1i(loc,val);
}

Shader::~Shader() { glDeleteProgram(shaderProgram); }

} // namespace TinyGl