#ifndef OBJLOADER_H
#define OBJLOADER_H

#include "Object.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <memory>
#include <stdexcept>

// Hilfsstruktur zur Kombination von v/vt/vn Indizes
struct IndexTriple {
    size_t vIdx;
    size_t vnIdx;

    bool operator==(const IndexTriple& other) const {
        return vIdx == other.vIdx && vnIdx == other.vnIdx;
    }
};

namespace std {
    template<>
    struct hash<IndexTriple> {
        std::size_t operator()(const IndexTriple& t) const {
            return (std::hash<size_t>()(t.vIdx) << 1) ^ std::hash<size_t>()(t.vnIdx);
        }
    };
}

/**
 * @brief Einlader für Wavefront OBJ-Dateien.
 *
 * Unterstützt aktuell:
 * - Positionen (v)
 * - Normalen (vn)
 * - Dreiecke (f) mit Triangulation
 *
 * Vorgesehen für später:
 * - Texturkoordinaten (vt)
 * - Materialien (mtllib, usemtl)
 * - Gruppen (g, o)
 */
class OBJLoader {
public:
    static std::unique_ptr<Object> load(const std::string& filepath) {
        auto obj = std::make_unique<Object>();
        std::vector<Vector> positions;
        std::vector<Vector> normals;
        // std::vector<Vector> texCoords;

        std::unordered_map<IndexTriple, size_t> vertexMap;

        std::ifstream file(filepath);
        if (!file) throw std::runtime_error("Failed to open: " + filepath);

        std::string line;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string type;
            iss >> type;

            if (type == "v") {
                Vector pos;
                iss >> pos.e[0] >> pos.e[1] >> pos.e[2];
                positions.push_back(pos);
            }
            else if (type == "vn") {
                Vector norm;
                iss >> norm.e[0] >> norm.e[1] >> norm.e[2];
                normals.push_back(norm);
            }
            /* // zweistellig
             else if (type == "vt") {
                Vector tex;
                iss >> tex.e[0] >> tex.e[1];
                texCoords.push_back(tex);
            }
            */
           else if (type == "f") {
            std::vector<size_t> indices;
            std::string token;
        
            while (iss >> token) {
                size_t v = 0, vn = 0;
                size_t slash1 = token.find('/');
                size_t slash2 = token.find('/', slash1 + 1);
        
                // Parse v index
                v = std::stoul(token.substr(0, slash1)) - 1;
        
                // Parse vn index if available
                if (slash2 != std::string::npos) {
                    vn = std::stoul(token.substr(slash2 + 1)) - 1;
                }
        
                IndexTriple key{v, vn};
        
                // Check for duplicates
                if (vertexMap.find(key) == vertexMap.end()) {
                    Vector pos = (v < positions.size()) ? positions[v] : Vector();
                    Vector norm = (vn < normals.size()) ? normals[vn] : Vector();
                    size_t index = obj->addVertex(Vertex(pos, norm));
                    vertexMap[key] = index;
                }
        
                indices.push_back(vertexMap[key]);
            }
        
            for (size_t i = 1; i + 1 < indices.size(); ++i) {
                obj->addTriangle(Triangle(indices[0], indices[i], indices[i + 1]));
            }
        }
        
         /* else if (type == "mtllib") {
                // Materialdatei laden (z.B. MaterialLoader::load(filename))
            } else if (type == "usemtl") {
                // Aktuelles Material merken (string name)
            } else if (type == "o" || type == "g") {
                // Objekt-/Gruppennamen parsen
            }*/
        }

        if (normals.empty()) {
            obj->computeNormals();
        }

        obj->setOriginalCounts(positions.size(), normals.size());
        return obj;
    }
};

#endif
