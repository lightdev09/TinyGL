#pragma once 
#include <filesystem>

namespace fs = std::filesystem;

enum class TextureWrap {
    Repeat,
    MirroredRepeat,
    ClampToEdge,
    ClampToBorder
};

enum class TextureFilter {
    Nearest,
    Linear,
    NearestMipmapNearest,
    LinearMipmapNearest,
    NearestMipmapLinear,
    LinearMipmapLinear
};

class Texture
{
    unsigned int texID{};
    TextureWrap wrapMode = TextureWrap::Repeat;
    TextureFilter filterMode = TextureFilter::Nearest;

    public:
        Texture(const fs::path& imagePath);
        ~Texture();
        bool bind();
        void setFilterMode(TextureFilter min_filter, TextureFilter mag_filter);
        void setWrapMode(TextureWrap wrap_s, TextureWrap wrap_t);
};