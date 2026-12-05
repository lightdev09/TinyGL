#include "gl_utils.hpp"
#include "glad/glad.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace TinyGl {

bool checkCompilation(unsigned int shader) {
  int success;
  char info[1024];
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(shader, 512, nullptr, info);
    std::cerr << "[Utils::Error]: Failed to compile shader: " << info << "\n";
    return false;
  }
  return true;
}

bool checkLink(unsigned int program) {
  int success;
  char info[1024];
  glGetProgramiv(program, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(program, 512, NULL, info);
    std::cerr << "[Utils::Error]: Failed to Link shader: " << info << "\n";
    return false;
  }
  return true;
}

std::string readfile(const fs::path &filepath) {
  if (!fs::exists(filepath)) {
    std::cerr << "[Util::Error]: Path does not exist\n";
    return {};
  }
  std::ifstream file(filepath);
  if (!file.is_open()) {
    std::cerr << "[Shader::Error] Unable to open Vertex Shader File\n";
    return {};
  }
  std::stringstream vsStream;
  vsStream << file.rdbuf();
  std::string result = vsStream.str();
  return result;
}

} // namespace TinyGl