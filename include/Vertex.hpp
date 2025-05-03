#ifndef VERTEX_H
#define VERTEX_H
#include "Vector.hpp"
#include "RGB.hpp"

/**
 * @brief Eckpunkt eines Dreiecks in 3D
 * Punkt mit Position, Normal und Attribute für Geometrie
*/
struct Vertex {
    Vector position;    // Position
    Vector normal;      // Normale/Richtung
    RGB color;          // Farbe
    // weitere Attribute (z.B. Textur), or create new struct Material that stores all

    // Konstruktor mit Position, Normale und Farbe
    Vertex(const Vector& pos, const Vector& norm = Vector(), const RGB& col = RGB::white())
    : position(pos), normal(norm), color(col) {}
};

#endif