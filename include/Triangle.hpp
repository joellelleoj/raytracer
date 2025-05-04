#ifndef TRIANGLE_H
#define TRIANGLE_H
#include <cstddef>

/**
 * @brief Dreieck gebildet aus Indizes von Vertex
*/
struct Triangle {
    size_t i0, i1, i2;

    // Konstruktor aus 3 Indizes
    Triangle(size_t ix0, size_t ix1, size_t ix2) : i0(ix0), i1(ix1), i2(ix2) {}
    // keine Rechenoperationen, alles im <Object> class
};

#endif