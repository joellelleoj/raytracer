#include "Object.hpp"

const Vertex& Object::getVertex(size_t index) const { return vertices.at(index); }
Vertex& Object::getVertex(size_t index) { return vertices.at(index); }

const Triangle& Object::getTriangle(size_t index) const { return triangles.at(index); }
Triangle& Object::getTriangle(size_t index) { return triangles.at(index); }

const std::vector<Vertex>& Object::getVertices() const { return vertices; }
const std::vector<Triangle>& Object::getTriangles() const { return triangles; }

size_t Object::addVertex(const Vertex& v) {
    vertices.push_back(v);
    return vertices.size() - 1;
}

void Object::addTriangle(size_t i0, size_t i1, size_t i2) {
    if (i0 >= vertices.size() || i1 >= vertices.size() || i2 >= vertices.size()) {
        throw std::out_of_range("Triangle index out of range.");
    }
    triangles.emplace_back(i0, i1, i2);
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

void Object::computeVertexNormals(bool smooth) {
    
    const size_t numVertices = vertices.size();

    // Flat shading: Triangle face normal is assigned to each triangle vertex
    if (!smooth) {
        for (size_t t = 0; t < triangles.size(); ++t) {
            const Triangle& tri = triangles[t];
            Normal faceNormal = getTriangleNormal(t);

            // may overwrite vertices shared by triangles
            vertices[tri.i0].normal = faceNormal;
            vertices[tri.i1].normal = faceNormal;
            vertices[tri.i2].normal = faceNormal;

            std::cout << "[Flat Normal] Triangle[" << t << "] → Norm = " << faceNormal << "\n";
        }
        return;
    }

    // Smooth shading: Vertex is averages over all connected triangles
    // accumulation buffer
    std::vector<Vector3> normalSums(numVertices, Vector3(0.0, 0.0, 0.0));
    std::vector<std::vector<size_t>> contributingTriangles(vertices.size());

    // Accumulate face normals per vertex
    for (size_t triIndex = 0; triIndex < triangles.size(); ++triIndex) {
        const Triangle& tri = triangles[triIndex];
        const Point3& a = vertices[tri.i0].position;
        const Point3& b = vertices[tri.i1].position;
        const Point3& c = vertices[tri.i2].position;

        Vector3 e1 = b - a;
        Vector3 e2 = c - a;
        Vector3 faceNormal = e1.cross(e2);

        if (faceNormal.isZero()) {
            std::cerr << "[Warning] Triangle[" << triIndex << "] produced zero normal (degenerate?)\n";
            continue;
        }
        normalSums[tri.i0] += faceNormal;
        normalSums[tri.i1] += faceNormal;
        normalSums[tri.i2] += faceNormal;

        contributingTriangles[tri.i0].push_back(triIndex);
        contributingTriangles[tri.i1].push_back(triIndex);
        contributingTriangles[tri.i2].push_back(triIndex);

        std::cout << "[Triangle Normal] Triangle[" << triIndex << "] Normal = "
                  << Normal(faceNormal.normalized()) << "\n";

    }

    // normalize and store result
    for (size_t i = 0; i < numVertices; ++i) {
        if (!normalSums[i].isZero()) {
            Vector3 avg = normalSums[i].normalized();
            vertices[i].normal = Normal(avg);

            std::cout << "[Vertex Normal] Vertex[" << i << "] = " << vertices[i].normal
                      << " | From Triangles: ";
            for (size_t t : contributingTriangles[i]) std::cout << t << " ";
            std::cout << "\n";
        } else {
            vertices[i].normal = Normal(); // default
            std::cout << "[Vertex Normal] Vertex[" << i << "] = default (0,1,0) [unused]\n";
        }
    }
}




// ---------------------------------
bool Object::intersect(const Ray& ray, HitInfo& hit) const {
    bool anyHit = false;
    double closestT = std::numeric_limits<double>::max();

    for (const Triangle& tri : triangles) {
        const Point3& a = vertices[tri.i0].position;
        const Point3& b = vertices[tri.i1].position;
        const Point3& c = vertices[tri.i2].position;

        Vector3 edge1 = b - a;
        Vector3 edge2 = c - a;
        Vector3 h = ray.direction.cross(edge2);
        double det = edge1.dot(h);

        if (std::abs(det) < 1e-8)
            continue;

        double invDet = 1.0 / det;
        Vector3 s = ray.origin - a;
        double u = invDet * s.dot(h);
        if (u < 0.0 || u > 1.0)
            continue;

        Vector3 q = s.cross(edge1);
        double v = invDet * ray.direction.dot(q);
        if (v < 0.0 || u + v > 1.0)
            continue;

        double t = invDet * edge2.dot(q);
        if (t < 1e-8 || t >= closestT)
            continue;

        // Valid closest hit
        closestT = t;
        hit.position = ray.at(t);
        hit.distance = t;
        hit.object = this;
        hit.normal = Normal((edge1.cross(edge2)).normalized()); // flat shading
        hit.hit = true;
        anyHit = true;
    }

    return anyHit;
}

// for testing Aufgabe 1
std::optional<Point3> Object::hitTriangle(
    const Ray& ray,
    const Triangle& tri,
    const std::vector<Vertex>& vertices) const
{
    constexpr double EPSILON = 1e-8;

    const Point3& a = vertices[tri.i0].position;
    const Point3& b = vertices[tri.i1].position;
    const Point3& c = vertices[tri.i2].position;

    Vector3 edge1 = b - a;
    Vector3 edge2 = c - a;
    Vector3 h = ray.direction.cross(edge2);
    double det = edge1.dot(h);

    if (std::abs(det) < EPSILON)
        return std::nullopt;

    double invDet = 1.0 / det;
    Vector3 s = ray.origin - a;
    double u = invDet * s.dot(h);

    if (u < 0.0 || u > 1.0)
        return std::nullopt;

    Vector3 q = s.cross(edge1);
    double v = invDet * ray.direction.dot(q);

    if (v < 0.0 || (u + v) > 1.0)
        return std::nullopt;

    double t = invDet * edge2.dot(q);
    if (t > EPSILON) {
        return ray.at(t);
    }

    return std::nullopt;
}

// for debuging obj
void Object::setOriginalCounts(size_t posCount, size_t normCount) {
    originalPositionCount = posCount;
    originalNormalCount = normCount;
}

size_t Object::getOriginalPositionCount() const { return originalPositionCount; }
size_t Object::getOriginalNormalCount() const { return originalNormalCount; }

bool Object::validate() const {
    bool allValid = true;
    for (const auto& v : vertices) {
        if (!v.isValid()) {
            std::cerr << "[Warning] Invalid vertex found.\n";
            allValid = false;
        }
    }
    for (const auto& tri : triangles) {
        if (!tri.isValid()) {
            std::cerr << "[Warning] Degenerate triangle found.\n";
            allValid = false;
        }
    }
    return allValid;
}

void Object::setMaterial(size_t triangleIndex, const std::string& name) {
    if (triangleIndex >= triangles.size()) {
        throw std::out_of_range("Invalid triangle index for material assignment");
    }
    if (triangleMaterialNames.size() < triangles.size()) {
        triangleMaterialNames.resize(triangles.size());
    }
    triangleMaterialNames[triangleIndex] = name;
}

const Material* Object::getMaterialForTriangle(size_t triangleIndex) const {
    if (triangleIndex >= triangleMaterialNames.size()) return nullptr;
    const std::string& name = triangleMaterialNames[triangleIndex];
    auto it = materials.find(name);
    if (it != materials.end()) {
        return &it->second;
    }
    return nullptr;
}

void Object::addMaterial(const Material& mat) {
    if (!mat.isValid()) {
        std::cerr << "[Material] Invalid material skipped: " << mat.name << "\n";
        return;
    }
    materials[mat.name] = mat;
}
