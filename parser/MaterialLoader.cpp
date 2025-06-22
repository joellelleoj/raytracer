#include "MaterialLoader.hpp"
#include "Algorithm.hpp"
#include <fstream>
#include <iostream>
#include <unordered_map>

/**
 * @brief Parses a .mtl material file and returns a map of name → Material
 */
std::unordered_map<std::string, Material> MaterialLoader::loadMTL(const std::string& filepath) {
    std::unordered_map<std::string, Material> materials;
    std::ifstream file(filepath);
    if (!file) {
        std::cerr << "[MTLParser] Cannot open file: " << filepath << "\\n";
        return materials;
    }

    std::string line;
    Material current;

    while (std::getline(file, line)) {
        line = algorithm::trim(line);
        if (line.empty() || line[0] == '#') continue;

        std::string type = algorithm::firstToken(line);
        std::string tail = algorithm::tail(line);
        auto floats = algorithm::parseFloatList(tail);

        if (type == "newmtl") {
            if (!current.name.empty() && current.isValid())
                materials[current.name] = current;
            current = Material();
            current.name = tail;
        } else if (type == "Ka" && floats.size() >= 3) current.Ka = Color3f(floats[0], floats[1], floats[2]);
        else if (type == "Kd" && floats.size() >= 3) current.Kd = Color3f(floats[0], floats[1], floats[2]);
        else if (type == "Ks" && floats.size() >= 3) current.Ks = Color3f(floats[0], floats[1], floats[2]);
        else if (type == "Tf" && floats.size() >= 3) current.Tf = Color3f(floats[0], floats[1], floats[2]);
        else if (type == "Ns" && !floats.empty()) current.Ns = floats[0];
        else if ((type == "d" || type == "Tr") && !floats.empty())
            current.d = (type == "Tr") ? (1.0f - floats[0]) : floats[0];
        else if (type == "Ni" && !floats.empty()) current.Ni = floats[0];
        else if (type == "illum" && !floats.empty()) current.illum = static_cast<int>(floats[0]);
    }

    if (!current.name.empty() && current.isValid())
        materials[current.name] = current;

    return materials;
}