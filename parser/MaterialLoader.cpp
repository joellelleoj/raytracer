#include "MaterialLoader.hpp"
#include "Algorithm.hpp" // Assumed to contain trim, firstToken, tail, parseFloatList

#include <fstream>
#include <iostream>
#include <unordered_map>
#include <string>
#include <filesystem> // For path manipulation if needed for texture paths

/**
 * @brief Parses a .mtl material file.
 *
 * This function reads material properties and texture map paths from an MTL file.
 *
 * @param filepath Path to the .mtl file.
 * @return A map of material names to Material objects.
 */
std::unordered_map<std::string, Material> MaterialLoader::loadMTL(const std::string& filepath) {
    std::unordered_map<std::string, Material> materials;
    std::ifstream file(filepath);
    if (!file) {
        std::cerr << "[MTLParser] Error: Failed to open MTL file: " << filepath << std::endl;
        return materials;
    }

    std::string line;
    Material currentMaterial;

    std::filesystem::path mtl_base_path = std::filesystem::path(filepath).parent_path();

    while (std::getline(file, line)) {
        line = algorithm::trim(line); 
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::string type = algorithm::firstToken(line);
        std::string tail = algorithm::tail(line);

        if (type == "newmtl") {
            if (!currentMaterial.name.empty()) {
                materials[currentMaterial.name] = currentMaterial;
            }
            currentMaterial = Material();
            currentMaterial.name = tail;
        }
        // Material Color Components
        else if (type == "Ka") {
            auto floats = algorithm::parseFloatList(tail, 3);
            currentMaterial.Ka = Color3f(floats[0], floats[1], floats[2]);
        } else if (type == "Kd") {
            auto floats = algorithm::parseFloatList(tail, 3);
            currentMaterial.Kd = Color3f(floats[0], floats[1], floats[2]);
        } else if (type == "Ks") {
            auto floats = algorithm::parseFloatList(tail, 3);
            currentMaterial.Ks = Color3f(floats[0], floats[1], floats[2]);
        } else if (type == "Ke") {
            auto floats = algorithm::parseFloatList(tail, 3);
            currentMaterial.Ke = Color3f(floats[0], floats[1], floats[2]);
        } else if (type == "Tf") {
            auto floats = algorithm::parseFloatList(tail, 3);
            currentMaterial.Tf = Color3f(floats[0], floats[1], floats[2]);
        }
        // Material Scalar Properties
        else if (type == "Ns") {
            currentMaterial.Ns = std::stof(tail);
        } else if (type == "d") {
            currentMaterial.d = std::stof(tail);
        } else if (type == "Tr") { 
            currentMaterial.d = 1.0f - std::stof(tail);
        } else if (type == "Ni") {
            currentMaterial.Ni = std::stof(tail);
        } else if (type == "illum") {
            currentMaterial.illum = std::stoi(tail);
        }

        // Texture Map Paths
        // Store texture paths relative to the MTL file's directory.
        else if (type == "map_Ka") {
            currentMaterial.map_Ka_path = (mtl_base_path / tail).string();
        } else if (type == "map_Kd") {
            currentMaterial.map_Kd_path = (mtl_base_path / tail).string();
        } else if (type == "map_Ks") {
            currentMaterial.map_Ks_path = (mtl_base_path / tail).string();
        } else if (type == "map_Ns") {
            currentMaterial.map_Ns_path = (mtl_base_path / tail).string();
        } else if (type == "map_d") {
            currentMaterial.map_d_path = (mtl_base_path / tail).string();
        } else if (type == "map_bump" || type == "bump") {
            currentMaterial.map_bump_path = (mtl_base_path / tail).string();
        } else if (type == "map_disp" || type == "disp") {
            currentMaterial.map_disp_path = (mtl_base_path / tail).string();
        }
    }

    if (!currentMaterial.name.empty()) {
        materials[currentMaterial.name] = currentMaterial;
    }

    return materials;
}