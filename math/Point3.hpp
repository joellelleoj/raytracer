#ifndef POINT3_HPP
#define POINT3_HPP

#include "Vector3.hpp"

/**
 * @brief Repräsentiert einen Punkt im 3D-Raum
 * 
 * Definiert Eckpunkt/Vertex position
 */
struct Point3 {
    double x, y, z;

    Point3() : x(0), y(0), z(0) {}
    Point3(double x, double y, double z) : x(x), y(y), z(z) {}

    // Get component by index (0=x, 1=y, 2=z)
    double getComponent(int axis) const {
        if (axis == 0) return x;
        if (axis == 1) return y;
        return z;
    }

    // Vektor von Punkt p zu Punkt this
    Vector3 operator-(const Point3& p) const {
        return Vector3(x - p.x, y - p.y, z - p.z);
    }

    // Neuer Punkt aus Punkt und Vektor erzeugen
    Point3 operator+(const Vector3& v) const {
        return Point3(x + v.x, y + v.y, z + v.z);
    }

    // Vektor zum Punkt addieren (in-place)
    Point3& operator+=(const Vector3& v) {
        x += v.x; y += v.y; z += v.z;
        return *this;
    }

    // Negativer Punkt
    Point3 neg() const {
        return Point3(-x, -y, -z);
    }

    // euklidische Abstand
    double distance(const Point3& p) const {
        return (*this - p).length();
    }

    // Prüft ob Punktwerte finite (begrenzt) sind
    bool isFinite() const {
        return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
    }    

    Point3 operator+(const Point3& p) const {
        return Point3(x + p.x, y + p.y, z + p.z);
    }

    Point3 operator*(double scalar) const {
        return Point3(x * scalar, y * scalar, z * scalar);
    }

    Point3 operator-(const Vector3& v) const {
        return Point3(x - v.x, y - v.y, z - v.z);
    }

};

inline std::ostream& operator<<(std::ostream& os, const Point3& p) {
    return os << "(" << p.x << ", " << p.y << ", " << p.z << ")";
}

inline bool operator==(const Point3& lhs, const Point3& rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z;
}

#endif
