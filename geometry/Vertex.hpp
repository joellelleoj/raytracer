#ifndef VERTEX_HPP
#define VERTEX_HPP
#include "../math/Point3.hpp"
#include "../math/Normal.hpp"

/**
 * @brief Eckpunkt eines Dreiecks in 3D mit Position und Normale
*/
struct Vertex {
    Point3 position;
    Normal normal;

    Vertex(const Point3& pos, const Normal& norm = Normal())
        : position(pos), normal(norm) {}

    // Prüft ob Vertex gültig ist
    bool isValid() const {
        return position.isFinite() && normal.isValid();
    }
};
#endif 