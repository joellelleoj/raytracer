#ifndef VERTEX_HPP
#define VERTEX_HPP
#include "../math/Point3.hpp"
#include "../math/Normal.hpp"
#include "../math/Vector2.hpp"
#include "../math/Vector3.hpp" // Added for tangent/bitangent

/**
 * @brief Eckpunkt eines Dreiecks in 3D mit Position und Normale
*/
struct Vertex {
    Point3 position;
    Normal normal;
    Vector2 texcoord;
    Vector3 tangent;
    Vector3 bitangent;

    Vertex(const Point3& p, const Normal& n = Normal(), const Vector2& tc = Vector2(0.0f, 0.0f))
        : position(p), normal(n), texcoord(tc) {}

    // Prüft ob Vertex gültig ist
    bool isValid() const {
        return position.isFinite() && normal.isValid();
    }
};
#endif