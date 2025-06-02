#ifndef VECTOR2_HPP
#define VECTOR2_HPP

#include <cmath>
#include <iostream>
#include <iomanip>

/**
 * @brief 2D-Vector speziell für Texturkoordinaten (u,v)
 * Typischer Wertebereich: [0, 1]
 */
struct Vector2 {
    double u = 0.0;
    double v = 0.0;

    Vector2() = default;
    Vector2(double u, double v) : u(u), v(v) {}

    bool isValid() const {
        return std::isfinite(u) && std::isfinite(v);
    }

    bool operator==(const Vector2& other) const {
        return std::abs(u - other.u) < 1e-8 && std::abs(v - other.v) < 1e-8;
    }

    Vector2 operator+(const Vector2& other) const {
        return Vector2(u + other.u, v + other.v);
    }

    Vector2 operator-(const Vector2& other) const {
        return Vector2(u - other.u, v - other.v);
    }

    Vector2 operator*(double scalar) const {
        return Vector2(u * scalar, v * scalar);
    }

    Vector2 operator/(double scalar) const {
        return Vector2(u / scalar, v / scalar);
    }

    Vector2& operator+=(const Vector2& other) {
        u += other.u; v += other.v;
        return *this;
    }

    Vector2& operator-=(const Vector2& other) {
        u -= other.u; v -= other.v;
        return *this;
    }

    Vector2& operator*=(double scalar) {
        u *= scalar; v *= scalar;
        return *this;
    }

    Vector2& operator/=(double scalar) {
        u /= scalar; v /= scalar;
        return *this;
    }

    friend std::ostream& operator<<(std::ostream& os, const Vector2& vec) {
        os << std::fixed << std::setprecision(3) << "(" << vec.u << ", " << vec.v << ")";
        return os;
    }
};

#endif
