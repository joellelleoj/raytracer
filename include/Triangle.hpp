#ifndef TRIANGLE_H
#define TRIANGLE_H
#include <array>
#include "Vertex.hpp"
#include "Material.hpp"

/**
 * @brief Dreieck gebildet aus Indizes von Vertex
*/
struct Triangle {
    size_t i0, i1, i2;

    // Konstruktor aus 3 Indizes
    Triangle(size_t ix0, size_t ix1, size_t ix2) : i0(ix0), i1(ix1), i2(ix2) {}
    // keine Rechenoperationen, alles im <Object> class

    // Getter
    std::array<Vertex, 3> getVertices(const std::vector<Vertex>& vertices) const {
        return { vertices.at(i0), vertices.at(i1), vertices.at(i2) };
    }
};

#endif