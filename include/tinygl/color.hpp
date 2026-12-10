#pragma once 
#include <cstdint>
#include <string>
#include "glm/vec3.hpp" // IWYU pragma: keep

namespace TinyGl {

struct Color{
    uint8_t r{}, g{}, b{};
    Color(uint8_t _r, uint8_t _g, uint8_t _b): r(_r), g(_g), b(_b){}
    Color(const std::string& hex);
    static Color toRGB(const std::string hex);
    glm::vec3 normalize()const;


    // Some predefine Colors 

    static const Color Red;
    static const Color Green;
    static const Color Blue;
    static const Color Yellow;
    static const Color Black;
    static const Color White;
    static const Color Grey;
    static const Color Cyan;
    static const Color Magenta;
    static const Color Orange;
    static const Color Purple;
    static const Color Pink;
    static const Color Teal;

};

} // namespace TinyGl