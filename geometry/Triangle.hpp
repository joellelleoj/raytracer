#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP
#include <array>
#include <cstddef> 

// Forward declaration to avoid circular include if Object includes Triangle
class Object;

/**
 * @brief Dreieck gebildet aus Indizes von Vertex
 * keine Rechenoperationen oder Methoden, alles im <Object> class
*/
struct Triangle {
    size_t i0, i1, i2;
    size_t index; // Automatisch vergebener Index (global for BVH)
    unsigned int smoothingGroup;

    const Object* parentObject = nullptr;
    size_t originalObjectTriangleIndex = std::numeric_limits<size_t>::max();

    // Statischer Zähler für alle Triangle-Objekte
    static size_t global_index_counter;

    Triangle(size_t a, size_t b, size_t c, unsigned int sg = 0)
        : i0(a), i1(b), i2(c), smoothingGroup(sg), index(global_index_counter++) {}   //hier wird der Index automatisch vergeben und danach hochgezählt

    // Overloaded constructor for BVH building
    Triangle(size_t a, size_t b, size_t c, unsigned int sg, const Object* obj, size_t objTriIdx)
        : i0(a), i1(b), i2(c), smoothingGroup(sg), index(global_index_counter++),
          parentObject(obj), originalObjectTriangleIndex(objTriIdx) {}

    // Gibt alle 3 Indizes als Array zurück
    std::array<size_t, 3> indices() const {
        return {i0, i1, i2};
    }

    // Prüft, ob das Dreieck gültig ist
    bool isValid() const {
        return i0 != i1 && i1 != i2 && i2 != i0;
    }
};

#endif