#ifndef COLOR3_HPP
#define COLOR3_HPP

#include <cstdint>
#include <iostream>
#include <algorithm>

struct Color3u8 {
    uint8_t r, g, b;

    Color3u8() : r(0), g(0), b(0) {}
    Color3u8(uint8_t red, uint8_t green, uint8_t blue) : r(red), g(green), b(blue) {}

    friend std::ostream& operator<<(std::ostream& os, const Color3u8& c) {
        return os << "Color3u8(" << int(c.r) << ", " << int(c.g) << ", " << int(c.b) << ")";
    }
};

struct Color3f {
    float r, g, b;

    Color3f() : r(0), g(0), b(0) {}
    Color3f(float red, float green, float blue)
        : r(clamp(red)), g(clamp(green)), b(clamp(blue)) {}

    static float clamp(float x) {
        return std::max(0.0f, std::min(1.0f, x));
    }

    Color3u8 to_u8() const {
        return Color3u8(
            static_cast<uint8_t>(std::round(r * 255.0f)),
            static_cast<uint8_t>(std::round(g * 255.0f)),
            static_cast<uint8_t>(std::round(b * 255.0f))
        );
    }

    static Color3f from_u8(const Color3u8& c) {
        return Color3f(c.r / 255.0f, c.g / 255.0f, c.b / 255.0f);
    }

    friend std::ostream& operator<<(std::ostream& os, const Color3f& c) {
        return os << "Color3f(" << c.r << ", " << c.g << ", " << c.b << ")";
    }
};

#endif
