#include "OBJLoader.hpp"

struct IndexTriple {
    size_t vIdx = 0;
    size_t vtIdx = 0;
    size_t vnIdx = 0;

    bool operator==(const IndexTriple& other) const {
        return vIdx == other.vIdx && vtIdx == other.vtIdx && vnIdx == other.vnIdx;
    }
};

namespace std {
    template <>
    struct hash<IndexTriple> {
        size_t operator()(const IndexTriple& idx) const {
            return ((std::hash<size_t>()(idx.vIdx) << 2)
                  ^ (std::hash<size_t>()(idx.vtIdx) << 1)
                  ^ std::hash<size_t>()(idx.vnIdx));
        }
    };
}

std::unique_ptr<Object> OBJLoader::load(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file) throw std::runtime_error("Failed to open OBJ file: " + filepath);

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
            }  else if (type == "vt") {
                auto values = algorithm::parseFloatList(tail, 2);
                texcoords.emplace_back(values[0], values[1]);
                } else if (type == "o") {
                obj->setName(tail);
            } else if (type == "usemtl") {
                currentMaterial = tail;
            } else if (type == "s") {
                if (tail == "off") {
                currentSmoothingGroup = 0;
                } else {
                currentSmoothingGroup = std::stoul(tail);
                }
            } else if (type == "f") {
            std::istringstream iss(tail);
            std::vector<std::string> tokens;
            std::string token;
            while (iss >> token) {
                tokens.push_back(token);
            }

            std::vector<size_t> vertexIndices;
            for (const auto& tok : tokens) {
                IndexTriple key = {};
                size_t v = 0, vt = 0, vn = 0;

                size_t s1 = tok.find('/');
                size_t s2 = tok.find('/', s1 + 1);

                v = std::stoul(tok.substr(0, s1));

                if (s1 != std::string::npos && tok[s1 + 1] != '/') {
                    vt = std::stoul(tok.substr(s1 + 1, s2 - s1 - 1));
                }

                if (s2 != std::string::npos) {
                    vn = std::stoul(tok.substr(s2 + 1));
                }
                
                key.vIdx = (v > 0) ? v - 1 : 0;
                key.vtIdx = (vt > 0) ? vt - 1 : 0;
                key.vnIdx = (vn > 0) ? vn - 1 : 0;

                if (vertexMap.find(key) == vertexMap.end()) {
                    const Point3& pos = positions[key.vIdx];
                    const Normal normal = (vn > 0) ? normals[key.vnIdx] : Normal();
                    const Vector2 texcoord = (vt > 0) ? texcoords[key.vtIdx] : Vector2(0.0f, 0.0f); 
                    Vertex vert(pos, normal, texcoord);
                    vertexMap[key] = obj->addVertex(vert);
                }
                vertexIndices.push_back(vertexMap[key]);
            }

            for (size_t i = 1; i + 1 < vertexIndices.size(); ++i) {
                obj->addTriangle(vertexIndices[0], vertexIndices[i], vertexIndices[i + 1], currentSmoothingGroup);
                size_t addedTriangleIndex = obj->getTriangles().size() - 1;
                obj->setMaterial(addedTriangleIndex, currentMaterial);
            }
            } else if (type == "mtllib") {
            std::filesystem::path basePath = std::filesystem::path(filepath).parent_path();
            std::string mtlPath = (basePath / tail).string();
            auto loadedMaterials = MaterialLoader::loadMTL(mtlPath);
            for (const auto& [name, mat] : loadedMaterials) {
                obj->addMaterial(mat);
            }
        }
    }
    return obj;
}