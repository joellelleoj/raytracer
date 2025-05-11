#ifndef RAY_HPP
#define RAY_HPP

#include "Vector3.hpp"
#include "Point3.hpp"

// inverse direction method needed

/**
 * @brief Repräsentiert einen Strahl im 3D-Raum mit Ursprung und Richtung
 * 
 * Richtung darf nicht (0,0,0) sein
 * Wird für Strahl-Dreieck-Schnitt, Kamera-Generierung und Lichtpfade verwendet.
 */
struct Ray {
private:
    static Vector3 validateDirection(const Vector3& dir) {
        if (dir.isZero()) {
            std::cerr << "[Ray] Warning: Ray direction was zero. Using default (0, 0, 1).\n";
            return Vector3(0, 0, 1);
        }
        return dir;
    }

public:
    Point3 origin;
    Vector3 direction;

    Ray() : origin(0,0,0), direction(0, 0, 1) {}
    Ray(const Point3& origin, const Vector3& direction)
    : origin(origin), direction(validateDirection(direction)) {}

    // Gibt den Punkt entlang des Strahls bei Parameter t zurück
    Point3 at(double t) const {
        return origin + direction * t;
    }

    // Prüft ob Richtung gültig ist
    bool isValid() const {
        return direction.isFinite() && !direction.isZero();
    }
};

#endif