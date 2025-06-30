#ifndef OBJECT_HPP
#define OBJECT_HPP

#include <vector>
#include <limits>
#include "../geometry/Vertex.hpp"
#include "../geometry/Triangle.hpp"
#include "../math/Ray.hpp"
#include "../math/HitInfo.hpp"
#include "../material/Material.hpp"
#include <unordered_map>
#include <optional>
#include <map>
#include <string>
#include "../math/Vector3.hpp"
#include "../math/Normal.hpp"
#include <algorithm>
#include <stdexcept>
#include <iostream> 
#include "../math/AABB.hpp"

/**
 * @brief Repräsentiert ein Objekt als Indexed Triangle Mesh
 */
class Object {
private:
    std::vector<Vertex> vertices;
    std::vector<Triangle> triangles;
    std::string name = "Untitled";

    std::unordered_map<std::string, Material> materials;
    std::vector<std::string> triangleMaterialNames;

public:
    // Getters
    const Vertex& getVertex(size_t index) const;
    Vertex& getVertex(size_t index);
    const Triangle& getTriangle(size_t index) const;
    Triangle& getTriangle(size_t index);
    const std::vector<Vertex>& getVertices() const;
    const std::vector<Triangle>& getTriangles() const;

    size_t addVertex(const Vertex& v);
    void addTriangle(size_t i0, size_t i1, size_t i2, unsigned int smoothingGroup);

    Vector3 getEdge(size_t tIdx, int edgeIdx) const;

    Normal getTriangleNormal(size_t tIdx) const;
    void computeVertexNormals();
    void setMaterial(size_t triangleIndex, const std::string& name);
    const Material* getMaterialForTriangle(size_t triangleIndex) const; 
    void addMaterial(const Material& mat);
    void setName(const std::string &newName);
    const std::string &getName() const;
    void computeTangentsAndBitangents();

    AABB getBoundingBox() const;
};

#endif
