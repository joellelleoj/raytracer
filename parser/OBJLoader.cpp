#include "OBJLoader.hpp"
// line 102 ignoriert aktuell Texturenkoordinaten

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
    std::unordered_map<std::string, Material> materials;
    std::string currentMaterial = "default";
    std::vector<const Material*> triangleMaterials;

    std::string line;
    size_t lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;
        line = algorithm::trim(line);
        if (line.empty() || line[0] == '#') continue;

        std::string type = algorithm::firstToken(line);
        std::string tail = algorithm::tail(line);

        try {
            if (type == "v") {
                auto values = algorithm::parseFloatList(tail, 4);
                if (values.size() != 3) throw std::runtime_error("Incomplete vertex position");
                positions.emplace_back(values[0], values[1], values[2]);
            } else if (type == "vn") {
                auto values = algorithm::parseFloatList(tail);
                if (values.size() != 3)
                    throw std::runtime_error("Invalid normal vector entry: expected 3 components");
                Vector3 vec(values[0], values[1], values[2]);
                double len = vec.length();
                if (std::abs(len - 1.0) > 1e-4)
                    throw std::runtime_error("Normal vector not unit length: length = " + std::to_string(len));
                normals.emplace_back(vec);
            }  else if (type == "vt") {
                auto values = algorithm::parseFloatList(tail);
                if (values.size() != 2)
                    //throw std::runtime_error("Invalid texture coordinate entry: expected exactly 2 values");
                    continue;
                texcoords.emplace_back(values[0], values[1]);
            } else if (type == "usemtl") {
                currentMaterial = tail;
            } else if (type == "f") {
                std::istringstream iss(tail);
                std::vector<std::string> tokens;
                std::string token;
                while (iss >> token) tokens.push_back(token);
            
                if (tokens.size() < 3) {
                    std::cerr << "[Warning] Invalid face with <3 vertices on line " << lineNumber << "\n";
                    continue;
                }
            
                // Temporary data for this face
                std::vector<IndexTriple> faceTriples;
                std::vector<size_t> faceVIndices;
            
                try {
                    for (const auto& tok : tokens) {
                        size_t v = 0, vt = 0, vn = 0;
                        size_t s1 = tok.find('/');
                        size_t s2 = tok.find('/', s1 + 1);
            
                        v = std::stoul(tok.substr(0, s1)) - 1;
                        if (s1 != std::string::npos && s2 > s1 + 1)
                            vt = std::stoul(tok.substr(s1 + 1, s2 - s1 - 1)) - 1;
                        if (s2 != std::string::npos)
                            vn = std::stoul(tok.substr(s2 + 1)) - 1;
            
                        if (v >= positions.size()) throw std::runtime_error("Vertex index out of bounds");
                        if (vn >= normals.size() && s2 != std::string::npos)
                            std::cerr << "[Warning] Normal index out of bounds on line " << lineNumber << "\n";
                        if (vt >= texcoords.size() && s1 != std::string::npos && s2 > s1)
                            //std::cerr << "[Warning] Texture coord index out of bounds on line " << lineNumber << "\n";
                            vt = 0; // oder: vt = std::numeric_limits<size_t>::max();
                        faceTriples.push_back({v, vt, vn});
                        faceVIndices.push_back(v);
                    }
                } catch (const std::exception& e) {
                    std::cerr << "[OBJLoader] Face parsing error on line " << lineNumber << ": " << e.what() << "\n";
                    continue;
                }
            
                // Degenerate triangle check (by position index)
                bool isDegenerate = false;
    for (size_t i = 1; i + 1 < faceVIndices.size(); ++i) {
        if (faceVIndices[0] == faceVIndices[i] ||
            faceVIndices[i] == faceVIndices[i + 1] ||
            faceVIndices[i + 1] == faceVIndices[0]) {
            std::cerr << "[Warning] Degenerate triangle (reused position index) on line " << lineNumber << "\n";
            isDegenerate = true;
            break;
        }
    }

    if (isDegenerate) continue;
            
                std::vector<size_t> vertexIndices;
                for (const auto& key : faceTriples) {
                    if (vertexMap.count(key) == 0) {
                        const Point3& pos = positions[key.vIdx];
                        const Normal normal = (key.vnIdx < normals.size()) ? normals[key.vnIdx] : Normal();
                        Vertex vert(pos, normal);
                        if (!vert.isValid()) {
                            std::cerr << "[Warning] Invalid vertex on line " << lineNumber << "\n";
                            vertexIndices.clear();
                            break;
                        }
                        vertexMap[key] = obj->addVertex(vert);
                    }
                    vertexIndices.push_back(vertexMap[key]);
                }
            
                // Ensure the vertex creation loop succeeded
                if (vertexIndices.size() != faceTriples.size()) {
                    std::cerr << "[Warning] Skipped face on line " << lineNumber << " due to vertex creation failure\n";
                    continue;
                }
            
                // Triangulate polygon
                for (size_t i = 1; i + 1 < vertexIndices.size(); ++i) {
                    size_t i0 = vertexIndices[0];
                    size_t i1 = vertexIndices[i];
                    size_t i2 = vertexIndices[i + 1];
            
                    // Check for degenerate triangle again at vertex level
                    if (i0 == i1 || i1 == i2 || i2 == i0) {
                        std::cerr << "[Warning] Triangle with duplicate vertex indices on line " << lineNumber << "\n";
                        continue;
                    }
            
                    Triangle tri(i0, i1, i2);
                    if (!tri.isValid()) {
                        std::cerr << "[Warning] Triangle failed .isValid() check on line " << lineNumber << "\n";
                        continue;
                    }
            
                    obj->addTriangle(i0, i1, i2);
                    obj->setMaterial(obj->getTriangles().size() - 1, currentMaterial);
                }
            } else if (type == "mtllib") {
                std::filesystem::path basePath = std::filesystem::path(filepath).parent_path();
                std::string mtlPath = (basePath / tail).string();
                auto loaded = MaterialLoader::loadMTL(mtlPath);
                materials.insert(loaded.begin(), loaded.end());
                for (const auto& [k, v] : loaded) {
                    obj->addMaterial(v);
                }
            } else if (type == "o" || type == "g") {
                std::cout << "[OBJ] Found group/object: " << tail << "\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "[OBJLoader] Line " << lineNumber << " error: " << e.what() << "\n";
        }
    }

    std::cout << "[OBJLoader] Recomputing triangle and vertex normals for validation and debugging...\n";
    obj->computeVertexNormals(true);
    std::cout << "Texture Anzahl: " << texcoords.size() << "\n";


    // debug unused positions
    std::vector<bool> used(positions.size(), false);
    for (const auto& [key, _] : vertexMap) {
        if (key.vIdx < used.size()) used[key.vIdx] = true;
    }
    size_t unusedCount  = 0;
    for (size_t i = 0; i < used.size(); ++i) {
        if (!used[i]) {
            //std::cerr << "[Warning] Unused vertex v[" << i << "]: " << positions[i] << "\n";
            ++unusedCount ;
        }
    }
    if (unusedCount  > 0) {
        std::cerr << "[OBJLoader] Total unused vertex positions: " << unusedCount  << "\n";
    }

    // for debuging obj
    obj->setOriginalCounts(positions.size(), normals.size());
    return obj;
}