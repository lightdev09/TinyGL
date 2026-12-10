#pragma once
#include <filesystem>
#include <memory>
#include "glm/gtc/matrix_transform.hpp" // IWYU pragma: keep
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
  Shader(const Shader&) = delete;
  Shader& operator=(const Shader&) = delete;
  static std::unique_ptr<Shader> fromSource(const char *vSource, const char *fSource);
  void setMat4(const char* name, const glm::mat4& matrix);
  void setInt(const char* name, const int val);
  ~Shader();
};
} // namespace TinyGl