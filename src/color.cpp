#include "tinygl/color.hpp"
#include <cctype>
#include <iostream>

namespace TinyGl {

Color::Color(const std::string &hex) {
  Color result{toRGB(hex)};
  r = result.r;
  g = result.g;
  b = result.b;
}

Color Color::toRGB(const std::string hex) {
  if (hex.size() != 7 || hex[0] != '#') {
    std::cerr << "[Color::Error]: Invalid Hex Code\n";
    return {0, 0, 0};
  }
  for (size_t i = 1; i < hex.size(); ++i) {
    if (!std::isxdigit(static_cast<unsigned char>(hex[i]))) {
      std::cerr << "[Color::Error]: Invalid Hex Code\n";
      return {0, 0, 0};
    }
  }
  uint8_t r = std::stoi(hex.substr(1, 2), nullptr, 16);
  uint8_t g = std::stoi(hex.substr(3, 2), nullptr, 16);
  uint8_t b = std::stoi(hex.substr(5, 2), nullptr, 16);
  return {r, g, b};
}

glm::vec3 Color::normalize()const { return {r / 255.0f, g / 255.0f, b / 255.0f}; }

const Color Color::Red = Color(255, 0, 0);
const Color Color::Green = Color(0, 255, 0);
const Color Color::Blue = Color(0, 0, 255);
const Color Color::Yellow = Color(255, 255, 0);
const Color Color::Black = Color(0, 0, 0);
const Color Color::White = Color(255, 255, 255);
const Color Color::Grey = Color(128, 128, 128);
const Color Color::Cyan = Color(0, 255, 255);
const Color Color::Magenta = Color(255, 0, 255);
const Color Color::Orange = Color(255, 165, 0);
const Color Color::Purple = Color(128, 0, 128);
const Color Color::Pink = Color(255, 105, 180);
const Color Color::Teal = Color(0, 128, 128);

} // namespace TinyGl
