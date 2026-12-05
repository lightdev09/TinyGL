#pragma once 
#include <filesystem>

namespace TinyGl {
namespace fs = std::filesystem;

class Shader
{
    private:
        unsigned int vertexShader = 0;
        unsigned int fragmentShader = 0;
        unsigned int shaderProgram =0;
        Shader(const fs::path& vShaderPath, const fs::path& fShaderPath);
        unsigned int compile(const char* source, const unsigned int shadertype);
        unsigned int link(const unsigned int shaderID);

    public:
        void use();
};
} // namespace TinyGl