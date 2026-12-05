#include "../include/shader.hpp"
#include "gl_utils.hpp"
#include "glad/glad.h"
#include <iostream>
#include <string>

namespace TinyGl {

Shader::Shader(const fs::path &vShaderPath, const fs::path &fShaderPath) {

  std::string vString = readfile(vShaderPath);
  if (vString.empty())
    return;
  const char *vSource = vString.c_str();
  unsigned int vertexShader = compile(vSource, GL_VERTEX_SHADER);
  if (!vertexShader)
    return;

  std::string fString = readfile(fShaderPath);
  if (fString.empty()) {
    glDeleteShader(vertexShader);
    return;
  }
  const char *fSource = fString.c_str();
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
  return;
}

unsigned int Shader::compile(const char *source,
                             const unsigned int shadertype) {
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

void Shader::use()
{
    if (!shaderProgram) {
        std::cerr<<"[Shader::error]: No program to use\n";
        return;
    }
    glUseProgram(shaderProgram);
}

Shader::~Shader()
{
    glDeleteProgram(shaderProgram);
}

} // namespace TinyGl