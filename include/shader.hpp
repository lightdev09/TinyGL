#pragma once
#include <filesystem>

namespace TinyGl {
namespace fs = std::filesystem;

class Shader {
private:
  Shader() = delete;
  unsigned int shaderProgram = 0;
  unsigned int compile(const char *source, const unsigned int shadertype);
  bool link(const unsigned int vshaderID, const unsigned int fshaderID);

public:
  Shader(const fs::path &vShaderPath, const fs::path &fShaderPath);
  ~Shader();
  void use();
};
} // namespace TinyGl