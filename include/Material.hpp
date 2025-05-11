#ifndef MATERIAL_H
#define MATERIAL_H
#include <vector>
#include <string>
#include "Vector.hpp"
#include "RGB.hpp"

// Material / Farbe des Dreiecks
struct Material {
    RGB color; // könnte später erweitert werden mit reflectivity, transparency etc.
};
#endif