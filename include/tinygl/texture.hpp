#pragma once 
#include <filesystem>
#include <memory>

namespace TinyGl {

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
    Texture() = default;

    public:
        Texture(const std::filesystem::path& imagePath);
        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;
        static std::unique_ptr<Texture> createWhite();
        ~Texture();
        bool bind();
        void setFilterMode(TextureFilter min_filter, TextureFilter mag_filter);
        void setWrapMode(TextureWrap wrap_s, TextureWrap wrap_t);
};

} // namespace TinyGl