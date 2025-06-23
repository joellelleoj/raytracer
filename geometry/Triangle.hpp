#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP
#include <array>

/**
 * @brief Dreieck gebildet aus Indizes von Vertex
 * keine Rechenoperationen oder Methoden, alles im <Object> class
*/
struct Triangle {
    size_t i0, i1, i2;
    size_t index; // Automatisch vergebener Index

    // Statischer Zähler für alle Triangle-Objekte
    static size_t global_index_counter;

    Triangle(size_t a, size_t b, size_t c)
        : i0(a), i1(b), i2(c), index(global_index_counter++) {}   //hier wird der Index automatisch vergeben und danach hochgezählt

    // Gibt alle 3 Indizes als Array zurück
    std::array<size_t, 3> indices() const {
        return {i0, i1, i2};
    }

    // Prüft, ob das Dreieck gültig ist
    bool isValid() const {
        return i0 != i1 && i1 != i2 && i2 != i0;
    }
};

// Initialisierung des statischen Members
size_t Triangle::global_index_counter = 0;

#endif