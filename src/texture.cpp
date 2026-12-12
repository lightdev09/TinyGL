#include "tinygl/texture.hpp"
#include "glad/glad.h"
#include "stb_image.h"
#include <iostream>

namespace TinyGl {

namespace {

GLint toGL(TextureWrap wrap) {
  switch (wrap) {
  case TextureWrap::Repeat:
    return GL_REPEAT;
  case TextureWrap::MirroredRepeat:
    return GL_MIRRORED_REPEAT;
  case TextureWrap::ClampToEdge:
    return GL_CLAMP_TO_EDGE;
  case TextureWrap::ClampToBorder:
    return GL_CLAMP_TO_BORDER;
  }
  return GL_REPEAT;
}

GLint toGL(TextureFilter filter) {
  switch (filter) {
  case TextureFilter::Nearest:
    return GL_NEAREST;
  case TextureFilter::Linear:
    return GL_LINEAR;
  case TextureFilter::NearestMipmapNearest:
    return GL_NEAREST_MIPMAP_NEAREST;
  case TextureFilter::LinearMipmapNearest:
    return GL_LINEAR_MIPMAP_NEAREST;
  case TextureFilter::NearestMipmapLinear:
    return GL_NEAREST_MIPMAP_LINEAR;
  case TextureFilter::LinearMipmapLinear:
    return GL_LINEAR_MIPMAP_LINEAR;
  }
  return GL_LINEAR;
}

} // namespace

Texture::Texture(const std::filesystem::path &imagePath) {
  if (!std::filesystem::exists(imagePath)) {
    std::cerr << "[Error::Texture]: Image path does not exists: " << imagePath << "\n";
    return;
  }
  glGenTextures(1, &texID);
  glBindTexture(GL_TEXTURE_2D, texID);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, toGL(wrapMode));
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, toGL(wrapMode));
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, toGL(filterMode));
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, toGL(filterMode));
  int width, height, nrChannels;
  unsigned char *data =
      stbi_load(imagePath.string().c_str(), &width, &height, &nrChannels, 0);
  GLenum format = nrChannels == 4 ? GL_RGBA : GL_RGB;
  if (data) {
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format,
                 GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
  } else {
    std::cerr << "Failed to load texture\n";
    stbi_image_free(data);
    glDeleteTextures(1, &texID);
    texID =0;
    return;
  }
  stbi_image_free(data);
}

std::unique_ptr<Texture> Texture::createWhite() {
  auto tex = std::unique_ptr<Texture>(new Texture());
  unsigned char whitePixel[4] = {255, 255, 255, 255};
  glGenTextures(1, &tex->texID);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, tex->texID);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               whitePixel);
  return tex;
}

Texture::~Texture()
{
    glDeleteTextures(1,&texID);
}
bool Texture::bind() {
  if (!texID) {
    return false;
  }
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texID);
  return true;
}
void Texture::setFilterMode(TextureFilter min_filter,
                            TextureFilter mag_filter) {
  if (mag_filter != TextureFilter::Nearest &&
      mag_filter != TextureFilter::Linear) {
    std::cerr << "[Error::Texture]: MAG filter only accepts Linear or Nearest\n";
    return;
  }
  if (!bind()) return;
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, toGL(min_filter));
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, toGL(mag_filter));
}

void Texture::setWrapMode(TextureWrap wrap_s, TextureWrap wrap_t) {
  if (!bind()) return;
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, toGL(wrap_s));
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, toGL(wrap_t));
}

} // namespace TinyGl