#ifndef OBJLOADER_HPP
#define OBJLOADER_HPP

#include "../geometry/Object.hpp"
#include "../geometry/Vertex.hpp"
#include "../geometry/Triangle.hpp"
#include "../math/Vector3.hpp"
#include "../math/Point3.hpp"
#include "../math/Normal.hpp"
#include "../math/Vector2.hpp"
#include "Algorithm.hpp"
#include "MaterialLoader.hpp"
#include <filesystem>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <memory>
#include <stdexcept>
#include <iostream>
#include <iomanip>

/**
 * @brief Einlader für Wavefront OBJ-Dateien.
 *
 * Vorgesehen für später:
 * - Gruppen (g, o)
 * - etc.
 */
// müsste optimiert werden da es parser und loader ist -> logik trennen
class OBJLoader {
public:
    static std::unique_ptr<Object> load(const std::string& filepath);
};

#endif