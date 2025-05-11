#ifndef MATERIALLOADER_HPP
#define MATERIALLOADER_HPP

#include "../material/Material.hpp"
#include <string>
#include <unordered_map>
#include "Algorithm.hpp"
#include <fstream>
#include <iostream>


class MaterialLoader {
public:
    static std::unordered_map<std::string, Material> loadMTL(const std::string& filepath);
};

#endif

