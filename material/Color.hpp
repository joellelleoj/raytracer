#ifndef COLOR3_HPP
#define COLOR3_HPP

#include <algorithm>
#include <iostream>

struct Color3 {
    float r, g, b;

    Color3() : r(0), g(0), b(0) {}
    Color3(float red, float green, float blue)
        : r(clamp(red)), g(clamp(green)), b(clamp(blue)) {}

    static Color3 white() { return Color3(1.0f, 1.0f, 1.0f); }
    static Color3 black() { return Color3(0.0f, 0.0f, 0.0f); } 

    bool isValid() const {
        return isInRange(r) && isInRange(g) && isInRange(b);
    }

    friend std::ostream& operator<<(std::ostream& os, const Color3& c) {
        return os << "(" << c.r << ", " << c.g << ", " << c.b << ")";
    }

private:
    static bool isInRange(float x) {
        return x >= 0.0f && x <= 1.0f;
    }

    static float clamp(float x) {
        return std::max(0.0f, std::min(1.0f, x));
    }
};

#endif