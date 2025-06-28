#include "OBJLoader.hpp"
#include "Algorithm.hpp"
#include "MaterialLoader.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

struct IndexTriple {
    size_t vIdx = 0, vtIdx = 0, vnIdx = 0;
    bool operator==(const IndexTriple& other) const {
        return vIdx == other.vIdx && vtIdx == other.vtIdx && vnIdx == other.vnIdx;
    }
};

namespace std {
    template <> struct hash<IndexTriple> {
        size_t operator()(const IndexTriple& idx) const {
            return hash<size_t>()(idx.vIdx) ^ (hash<size_t>()(idx.vtIdx) << 1);
        }
    };
}

std::unique_ptr<Object> OBJLoader::load(const std::string& filepath, const std::string& basePath) {
    std::string fullPath = basePath.empty() ? filepath : (std::filesystem::path(basePath) / filepath).string();
    
    std::ifstream file(fullPath);
    if (!file) {
        std::cerr << "--- [OBJLoader] Critical Error ---" << std::endl;
        std::cerr << "Failed to open OBJ file at resolved path: " << fullPath << std::endl;
        throw std::runtime_error("Failed to open OBJ file: " + fullPath);
    }
     std::cout << "[OBJLoader] Successfully opened: " << fullPath << std::endl;


    auto obj = std::make_unique<Object>();
    std::vector<Point3> positions;
    std::vector<Normal> normals;
    std::vector<Vector2> texcoords;
    std::unordered_map<IndexTriple, size_t> vertexMap;
    std::string currentMaterial = "default";
    unsigned int currentSmoothingGroup = 0;

    std::string line;
    while (std::getline(file, line)) {
        line = algorithm::trim(line);
        if (line.empty() || line[0] == '#') continue;

        std::string type = algorithm::firstToken(line);
        std::string tail = algorithm::tail(line);

        if (type == "v") {
            auto values = algorithm::parseFloatList(tail, 3);
            positions.emplace_back(values[0], values[1], values[2]);
        } else if (type == "vn") {
            auto values = algorithm::parseFloatList(tail, 3);
            normals.emplace_back(values[0], values[1], values[2]);
        } else if (type == "vt") {
            auto values = algorithm::parseFloatList(tail, 2);
            texcoords.emplace_back(values[0], values[1]);
        } else if (type == "o") {
            obj->setName(tail);
        } else if (type == "usemtl") {
            currentMaterial = tail;
        } else if (type == "s") {
            currentSmoothingGroup = (tail == "off") ? 0 : std::stoul(tail);
        } else if (type == "f") {
            std::istringstream iss(tail);
            std::vector<std::string> tokens;
            std::string token;
            while (iss >> token) tokens.push_back(token);

            std::vector<size_t> vertexIndices;
            for (const auto& tok : tokens) {
                IndexTriple key = {};
                std::stringstream tokenStream(tok);
                std::string segment;
                
                // Vertex position index
                std::getline(tokenStream, segment, '/');
                if (!segment.empty()) key.vIdx = std::stoul(segment) - 1;
                
                // Vertex texture coordinate index
                if (tokenStream.peek() != '/') {
                    std::getline(tokenStream, segment, '/');
                    if (!segment.empty()) key.vtIdx = std::stoul(segment) - 1;
                } else {
                    tokenStream.get(); // Skip the extra '/' for v//vn format
                }
                
                // Vertex normal index
                std::getline(tokenStream, segment, '/');
                if (!segment.empty()) key.vnIdx = std::stoul(segment) - 1;

                if (vertexMap.find(key) == vertexMap.end()) {
                    Vertex vert(positions.at(key.vIdx));
                    if(key.vnIdx < normals.size()) vert.normal = normals.at(key.vnIdx);
                    if(key.vtIdx < texcoords.size()) vert.texcoord = texcoords.at(key.vtIdx);
                    vertexMap[key] = obj->addVertex(vert);
                }
                vertexIndices.push_back(vertexMap[key]);
            }

            for (size_t i = 1; i + 1 < vertexIndices.size(); ++i) {
                obj->addTriangle(vertexIndices[0], vertexIndices[i], vertexIndices[i + 1], currentSmoothingGroup);
                obj->setMaterial(obj->getTriangles().size() - 1, currentMaterial);
            }
        } else if (type == "mtllib") {
            std::filesystem::path mtlBasePath = std::filesystem::path(fullPath).parent_path();
            std::string mtlPath = (mtlBasePath / tail).string();
            auto loadedMaterials = MaterialLoader::loadMTL(mtlPath);
            for (const auto& [name, mat] : loadedMaterials) {
                obj->addMaterial(mat);
            }
        }
    }
    
    if (!normals.empty() && !texcoords.empty()) {
        obj->computeTangentsAndBitangents();
    }
    
    return obj;
}