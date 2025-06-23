#ifndef VECTOR_HPP
#define VECTOR_HPP
#include <cmath>
#include <iostream>

/**
 * @brief Repräsentiert einen 3D-Vektor für Richtungen
 */
struct Vector3 {
    double x, y, z;

    // Konstruktor
    Vector3() :  x(0), y(0), z(0) {}
    Vector3(double x, double y, double z) : x(x), y(y), z(z) {}

        
    // Get component by index (0=x, 1=y, 2=z)
    double getComponent(int axis) const {
        if (axis == 0) return x;
        if (axis == 1) return y;
        return z;
    }

    // Addition zweier Vektoren
    Vector3 operator+(const Vector3& v) const {
        return Vector3(x + v.x, y + v.y, z + v.z);
    }

    // Subtraktion zweier Vektoren 
    Vector3 operator-(const Vector3& v) const {
        return Vector3(x - v.x, y - v.y, z - v.z);
    }

    // Multiplikation mit Skalar
    Vector3 operator*(double scalar) const {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }

    // Division durch Skalar
    Vector3 operator/(double scalar) const {
        return Vector3(x / scalar, y / scalar, z / scalar);
    }

    // In-place Operationen
    Vector3& operator+=(const Vector3& v) {
        x += v.x; y += v.y; z += v.z;
        return *this;
    }

    Vector3& operator-=(const Vector3& v) {
        x -= v.x; y -= v.y; z -= v.z;
        return *this;
    }

    Vector3& operator*=(double scalar) {
        x *= scalar; y *= scalar; z *= scalar;
        return *this;
    }

    Vector3& operator/=(double scalar) {
        x /= scalar; y /= scalar; z /= scalar;
        return *this;
    }

    // Verleicht zwei Vektoren auf Gleichheit
    bool operator==(const Vector3& v) const {
        return x == v.x && y == v.y && z == v.z;
    }

    // Vektorlänge
    double length() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    // Skalarprodutk zweier Vektoren
    double dot(const Vector3& v) const {
        return x * v.x + y * v.y + z * v.z;
    }

    // Kreuzprodukt zweier Vektoren
    Vector3 cross(const Vector3& v) const {
        return Vector3 (
            y * v.z - z * v.y,
            z * v.x - x * v.z,
            x * v.y - y * v.x
        );
    }

    // Negativer Vektor
    Vector3 flip() const {
        return Vector3(-x, -y, -z);
    }

    // Normierter Vektor mit Länge 1
    Vector3 normalized() const {
        double len = length();
        if (len == 0.0) {
            std::cerr << "[Vector3] Warning: Trying to normalize zero vector. Returning (1,0,0).\n";
            return Vector3(1, 0, 0);
        }
        return *this / len;
    }

    // Prüft ob Werte Null sind
    bool isZero(double eps = 1e-8) const {
        return std::abs(x) < eps && std::abs(y) < eps && std::abs(z) < eps;
    } 

    // Prüft ob Werte finite (begrenzt) sind
    bool isFinite() const {
        return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
    }

};

inline std::ostream& operator<<(std::ostream& os, const Vector3& v) {
    return os << "(" << v.x << ", " << v.y << ", " << v.z << ")";
}

#endif