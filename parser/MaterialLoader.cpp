#include "MaterialLoader.hpp"
#include "Algorithm.hpp"
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <string>
#include <filesystem>

std::unordered_map<std::string, Material> MaterialLoader::loadMTL(const std::string& filepath) {
    std::unordered_map<std::string, Material> materials;
    std::ifstream file(filepath);
    if (!file) {
        std::cerr << "[MTLParser] Error: Failed to open MTL file: " << filepath << std::endl;
        return materials;
    }

    std::cout << "[MTLParser] Loading materials from: " << filepath << std::endl;
    Material currentMaterial;
    std::filesystem::path mtl_base_path = std::filesystem::path(filepath).parent_path();

    std::string line;
    while (std::getline(file, line)) {
        line = algorithm::trim(line); 
        if (line.empty() || line[0] == '#') continue;

        std::string type = algorithm::firstToken(line);
        std::string tail = algorithm::tail(line);

        auto process_texture_path = [&](const std::string& raw_path) {
            std::filesystem::path texture_path(raw_path);
            return (mtl_base_path / texture_path).lexically_normal().string();
        };

        if (type == "newmtl") {
            if (!currentMaterial.name.empty()) {
                materials[currentMaterial.name] = currentMaterial;
            }
            currentMaterial = Material();
            currentMaterial.name = tail;
        }
        else if (type == "Ka") { auto f = algorithm::parseFloatList(tail, 3); currentMaterial.Ka = Color3f(f[0], f[1], f[2]); }
        else if (type == "Kd") { auto f = algorithm::parseFloatList(tail, 3); currentMaterial.Kd = Color3f(f[0], f[1], f[2]); }
        else if (type == "Ks") { auto f = algorithm::parseFloatList(tail, 3); currentMaterial.Ks = Color3f(f[0], f[1], f[2]); }
        else if (type == "Ke") { auto f = algorithm::parseFloatList(tail, 3); currentMaterial.Ke = Color3f(f[0], f[1], f[2]); }
        else if (type == "Ns") { currentMaterial.Ns = std::stof(tail); }
        else if (type == "d")  { currentMaterial.d = std::stof(tail); }
        else if (type == "Ni") { currentMaterial.Ni = std::stof(tail); }
        else if (type == "illum") { currentMaterial.illum = std::stoi(tail); }
        else if (type == "map_Kd") { currentMaterial.map_Kd_path = process_texture_path(tail); }
        else if (type == "map_Ks") { currentMaterial.map_Ks_path = process_texture_path(tail); }
        else if (type == "map_Bump" || type == "bump") { currentMaterial.map_bump_path = process_texture_path(tail); }
    }

    // --- CRITICAL FIX ---
    // Save the very last material in the file.
    if (!currentMaterial.name.empty()) {
        materials[currentMaterial.name] = currentMaterial;
    }

    return materials;
}