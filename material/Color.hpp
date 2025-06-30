#ifndef COLOR3_HPP
#define COLOR3_HPP

#include <cstdint>
#include <iostream>
#include <algorithm>
#include <cmath>

/**
 * @brief Represents an 8-bit unsigned integer color (0-255 per channel).
 */
struct Color3u8 {
    uint8_t r, g, b;

    Color3u8() : r(0), g(0), b(0) {}
    Color3u8(uint8_t red, uint8_t green, uint8_t blue) : r(red), g(green), b(blue) {}

    friend std::ostream& operator<<(std::ostream& os, const Color3u8& c) {
        return os << "Color3u8(" << static_cast<int>(c.r) << ", " << static_cast<int>(c.g) << ", " << static_cast<int>(c.b) << ")";
    }
};

/**
 * @brief Represents a floating-point color (0.0-1.0 per channel).
 */
struct Color3f {
    float r, g, b;

    Color3f() : r(0), g(0), b(0) {}
    Color3f(float red, float green, float blue)
        : r(red), g(green), b(blue) {}

    // Clamp color values to the [0.0, 1.0] range for final output
    static float clamp(float x) {
        return std::max(0.0f, std::min(1.0f, x));
    }

    // Convert to 8-bit color, clamping values first.
    Color3u8 to_u8() const {
        return Color3u8(
            static_cast<uint8_t>(std::round(clamp(r) * 255.0f)),
            static_cast<uint8_t>(std::round(clamp(g) * 255.0f)),
            static_cast<uint8_t>(std::round(clamp(b) * 255.0f))
        );
    }

    static Color3f from_u8(const Color3u8& c) {
        return Color3f(c.r / 255.0f, c.g / 255.0f, c.b / 255.0f);
    }
    
    Color3f operator+(const Color3f& other) const {
        return Color3f(r + other.r, g + other.g, b + other.b);
    }
    
    Color3f operator*(float scalar) const {
        return Color3f(r * scalar, g * scalar, b * scalar);
    }
    
    Color3f& operator+=(const Color3f& other) {
        r += other.r;
        g += other.g;
        b += other.b;
        return *this;
    }

    friend std::ostream& operator<<(std::ostream& os, const Color3f& c) {
        return os << "Color3f(" << c.r << ", " << c.g << ", " << c.b << ")";
    }
};

#endif
