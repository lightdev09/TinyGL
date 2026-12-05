#pragma once
#include <filesystem>
namespace fs = std::filesystem;

namespace TinyGl {
    bool checkCompilation(unsigned int shader);
    bool checkLink(unsigned int program);
    std::string readfile(const fs::path& filepath);

}
