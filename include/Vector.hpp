#ifndef VECTOR_H
#define VECTOR_H
#include <cmath>
#include <iostream>

/**
 * @brief 3D Vektor (Position, Richtung) für mathematische Operationen
*/
struct Vector{
    double e[3];

    // Standardkonstruktor mit (0,0,0) initialisiert
    Vector() : e{0,0,0} {}
    // Konstruktor mit x-, y-, z- Komponente
    Vector(double x, double y, double z) : e{x,y,z}{}

    //Addition (in-place)
    Vector& operator+=(const Vector& v) {
        e[0] += v.e[0];
        e[1] += v.e[1];
        e[2] += v.e[2];
        return *this;
    }

    // Subtraktion (in-place)
    Vector& operator-=(const Vector& v) {
        e[0] -= v.e[0];
        e[1] -= v.e[1];
        e[2] -= v.e[2];
        return *this;
    }

    // Multiplikation mit Skalar (in-place)
    Vector& operator*=(double t) {
        e[0] *= t;
        e[1] *= t;
        e[2] *= t;
        return *this;
    }

    // Division durch Skalar (in-place)
    Vector& operator/=(double t) {
        return *this *= 1.0 / t;
    }

    // Verleicht zwei Vektoren auf Gleichheit
    bool operator==(const Vector& v) const {
        return e[0] == v.e[0] && e[1] == v.e[1] && e[2] == v.e[2];
     }

    // Addition
    Vector operator+(const Vector& v) const {
        return Vector(e[0] + v.e[0], e[1] + v.e[1], e[2] + v.e[2]);
    }

    // Subtraktion
    Vector operator-(const Vector& v) const {
        return Vector(e[0] - v.e[0], e[1] - v.e[1], e[2] - v.e[2]);
    }   
    
    // Multiplikation mit Skalar
    Vector operator*(double t) const {
        return Vector(e[0] * t, e[1] * t, e[2] * t);
    }

    // Kreuzprodukt
    Vector cross(const Vector& v) const {
        return Vector(
            e[1] * v.e[2] - e[2] * v.e[1],
            e[2] * v.e[0] - e[0] * v.e[2],
            e[0] * v.e[1] - e[1] * v.e[0]
        );
    }

    // Normiert Vektor auf Länge 1
    Vector& normalize() {
        double len = length();
        if (len != 0.0) {
            *this /= len;
        }
        return *this;
    }

    // Berechnet Länge des Vektors
    double length() const {
        return std::sqrt(e[0]*e[0] + e[1]*e[1] + e[2]*e[2]);
    }
};

//Skalarprodukt zweier Vektoren
inline double dot(const Vector& a, const Vector& b) {
    return a.e[0]*b.e[0] + a.e[1]*b.e[1] + a.e[2]*b.e[2];
}

// Stream-Ausgabe eines Vektors
inline std::ostream& operator<<(std::ostream& os, const Vector& v) {
    os << "(" << v.e[0] << ", " << v.e[1] << ", " << v.e[2] << ")";
    return os;
}

// Alias für die Verwendung als Punkt oder als Rechtungsvektor
using Point = Vector;
using Direction = Vector;

#endif 