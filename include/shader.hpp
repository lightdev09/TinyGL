#pragma once
#include <filesystem>
#include <memory>

namespace TinyGl {
namespace fs = std::filesystem;
class Renderer;
class Shader {
  friend class Renderer;
private:
  Shader() = default;
  unsigned int shaderProgram = 0;
  unsigned int compile(const char *source, const unsigned int shadertype);
  bool link(const unsigned int vshaderID, const unsigned int fshaderID);
  void buildFromSource(const char *vSource, const char *fSource);
  void use();

public:
  Shader(const fs::path &vShaderPath, const fs::path &fShaderPath);
  static std::unique_ptr<Shader> fromSource(const char *vSource, const char *fSource);
  ~Shader();
};
} // namespace TinyGl