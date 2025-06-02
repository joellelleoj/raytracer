#ifndef NORMAL_HPP
#define NORMAL_HPP
#include "Vector3.hpp"

/**
 * @brief Repräsentiert einen normierten Vektor
 * 
 * Eine Normal hat immer Länge 1 und dient zur
 * Beschreibung von Flächenorientierungen
 */
struct Normal {
private:
    Vector3 n;

    static Vector3 safeNormalize(const Vector3& v) {
        double len = v.length();
        if (len == 0.0) {
            std::cerr << "[Normal] Warning: Tried to normalize zero vector. Using default (0,1,0).\n";
            return Vector3(0, 1, 0);
        }
        return v / len;
    }

public:
    Normal() : n(0, 1, 0) {}
    Normal(double x, double y, double z) : n(safeNormalize(Vector3(x, y, z))) {}
    explicit Normal(const Vector3& v) : n(safeNormalize(v)) {}
    
    // z.B. für Beleuchtung
    double dot(const Vector3& v) const {
        return n.dot(v);
    }

    // Rückgabe als Vektor
    Vector3 asVector() const {
        return n;
    }

    // z.B. für reflektierende Flächen
    Normal flipped() const {
        return Normal(-n.x, -n.y, -n.z);
    }

    // Prüft ob Normale gültig ist
    bool isValid(double eps = 1e-8) const {
        return !n.isZero(eps) && n.isFinite();
    }

    friend std::ostream& operator<<(std::ostream& os, const Normal& a) {
        return os << "Normal(" << a.n.x << ", " << a.n.y << ", " << a.n.z << ")";
    }
};
#endif