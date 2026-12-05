#include "../include/shader.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "gl_utils.hpp"
#include "glad/glad.h"

namespace TinyGl {

Shader::Shader(const fs::path& vShaderPath, const fs::path& fShaderPath)
{
    
    std::string vString= TinyGl::readfile(vShaderPath);
    const char* vSource = vString.c_str();

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader,1,&vSource,nullptr);
    if (!checkCompilation(vertexShader)) {
        return;
    }
    std::cout<<"[Shader::Success]: Vertex Shader Compiled Succesfully\n";

    std::ifstream fShader(fShaderPath);
    if (!fShader.is_open()) {
        std::cerr<<"[Shader::Error]: Unable to open Fragment File\n";
        return;
    }
    std::stringstream fsStrem;
    fsStrem << fShader.rdbuf();
    std::string fString = fsStrem.str();
    const char* fSource = fString.c_str();

    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader,1,&fSource,nullptr);
    if (!checkCompilation(fragmentShader)) {
        return;
    }
    std::cout<<"[Shader::Success]: Fragment Shader Compiled Succesfully\n";

}

unsigned int Shader::compile(const char *source, const unsigned int shadertype)
{
    unsigned int vertexShader = glCreateShader(shadertype);
    glShaderSource(vertexShader,1,&source, nullptr);
    if (!checkCompilation(vertexShader)) {
        return 0;
    }
    std::cout<<"[Shader::Success]: Shader Compiled Succesfully\n";
    return vertexShader;
}

} // namespace TinyGl