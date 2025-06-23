#include "Object.hpp"

size_t Triangle::global_index_counter = 0;

const Vertex& Object::getVertex(size_t index) const { return vertices.at(index); }
Vertex& Object::getVertex(size_t index) { return vertices.at(index); }

const Triangle& Object::getTriangle(size_t index) const { return triangles.at(index); }
Triangle& Object::getTriangle(size_t index) { return triangles.at(index); }

const std::vector<Vertex>& Object::getVertices() const { return vertices; }
const std::vector<Triangle>& Object::getTriangles() const {
    return triangles;
}

size_t Object::addVertex(const Vertex& v) {
    vertices.push_back(v);
    return vertices.size() - 1;
}

void Object::addTriangle(size_t i0, size_t i1, size_t i2, unsigned int smoothingGroup) {
    if (i0 >= vertices.size() || i1 >= vertices.size() || i2 >= vertices.size()) {
        throw std::out_of_range("Triangle index out of range.");
    }
    triangles.emplace_back(i0, i1, i2, smoothingGroup);
}

Vector3 Object::getEdge(size_t tIdx, int edgeNum) const {
    const Triangle& t = triangles.at(tIdx);

    switch (edgeNum) {
        case 0: return vertices[t.i1].position - vertices[t.i0].position;
        case 1: return vertices[t.i2].position - vertices[t.i1].position;
        case 2: return vertices[t.i0].position - vertices[t.i2].position;
        default: throw std::out_of_range("Invalid edge number");
    }
}

Normal Object::getTriangleNormal(size_t tIdx) const {
    const Triangle& t = triangles.at(tIdx);

    const Point3& a = vertices[t.i0].position;
    const Point3& b = vertices[t.i1].position;
    const Point3& c = vertices[t.i2].position;

    Vector3 e0 = b - a; // Edge AB
    Vector3 e1 = c - a; // Edge AC

    Vector3 cross = e0.cross(e1);

    if (cross.length() < 1e-8) {
        std::cerr << "[Warning] Triangle " << tIdx << " has zero-length normal. Using default.\n";
        return Normal(); // default (0,1,0)
    }
    return Normal(cross.normalized());
}

void Object::computeVertexNormals() {
    std::map<size_t, std::map<unsigned int, Vector3>> vertexNormalAccumulator;

    for (size_t triIndex = 0; triIndex < triangles.size(); ++triIndex) {
        const Triangle& tri = triangles[triIndex];
        const Point3& p0 = vertices[tri.i0].position;
        const Point3& p1 = vertices[tri.i1].position;
        const Point3& p2 = vertices[tri.i2].position;

        Vector3 edge1 = p1 - p0;
        Vector3 edge2 = p2 - p0;
        Vector3 faceNormalVector = edge1.cross(edge2); 

        if (faceNormalVector.isZero()) {
            std::cerr << "[Object] Warning: Triangle[" << triIndex << "] has a zero-length face normal. Skipping for vertex normal calc.\n";
            continue; // Skip degenerate triangles
        }

        for (size_t vertexIndex : tri.indices()) {
            vertexNormalAccumulator[vertexIndex][tri.smoothingGroup] += faceNormalVector;
        }
    }

    for (auto& v : vertices) {
        v.normal = Normal(0, 0, 0);
    }

    for (auto const& [vertexIndex, groupMap] : vertexNormalAccumulator) {
        Vector3 finalNormalVector;
        for (auto const& [smoothingGroup, accumulatedNormal] : groupMap) {
            if (!accumulatedNormal.isZero()) {
                finalNormalVector += accumulatedNormal.normalized();
            }
        }
        
        if (!finalNormalVector.isZero()) {
            vertices[vertexIndex].normal = Normal(finalNormalVector.normalized());
        } else {
            vertices[vertexIndex].normal = Normal(); 
            std::cerr << "[Object] Warning: Vertex " << vertexIndex << " has a zero final normal after smoothing. Assigning default.\n";
        }
    }
}

void Object::setMaterial(size_t triangleIndex, const std::string& name) {
    if (triangleIndex >= triangles.size()) {
        throw std::out_of_range("Invalid triangle index for material assignment");
    }
    if (triangleMaterialNames.size() <= triangleIndex) {
        triangleMaterialNames.resize(triangleIndex + 1);
    }
    triangleMaterialNames[triangleIndex] = name;
}

const Material* Object::getMaterialForTriangle(size_t triangleIndex) const {
    if (triangleIndex >= triangleMaterialNames.size() || triangleMaterialNames[triangleIndex].empty()) {
        std::cerr << "[Object] Warning: No material name for triangle index " << triangleIndex << " or index out of bounds.\n";
        return nullptr;
    }
    const std::string& name = triangleMaterialNames[triangleIndex];
    auto it = materials.find(name);
    if (it != materials.end()) {
        return &it->second;
    } else {
        std::cerr << "[Object] Error: Material '" << name << "' (for triangle " << triangleIndex << ") not found in object's material map.\n";
        return nullptr;
    }
}

void Object::addMaterial(const Material& mat) {
    if (!mat.isValid()) {
        std::cerr << "[Material] Invalid material skipped: " << mat.name << "\n";
        return;
    }
    materials[mat.name] = mat;
}

void Object::setName(const std::string& newName) {
    this->name = newName;
}

const std::string& Object::getName() const {
    return name;
}