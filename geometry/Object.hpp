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


/**
 * @brief Repräsentiert ein Objekt als Indexed Triangle Mesh
 */
class Object {
private:
    std::vector<Vertex> vertices;
    std::vector<Triangle> triangles;


    // for later, needs to be optimized
    std::vector<std::string> triangleMaterialNames; // Maps triangle index → material name
    std::unordered_map<std::string, Material> materials;

    // for debugging obj
    size_t originalPositionCount = 0;
    size_t originalNormalCount = 0;

public:
    // Getters
    const Vertex& getVertex(size_t index) const;
    Vertex& getVertex(size_t index);
    const Triangle& getTriangle(size_t index) const;
    Triangle& getTriangle(size_t index);
    const std::vector<Vertex>& getVertices() const;
    const std::vector<Triangle>& getTriangles() const;

    // Geometrie (in vektor-datenstruktur) hinzugügen
    size_t addVertex(const Vertex& v);
    void addTriangle(size_t i0, size_t i1, size_t i2);

    /**
     * @brief Gibt eine Kante eines Dreiecks zurück
     * Counterclockwise vertex winding (0->1->2)
     * @param tIdx Index des Dreiecks in der Vectordatenstruktur
     * @param edgeIdx Nummer der Kante 
     * @return Der Richtungsvektor der Kante
     */
    Vector3 getEdge(size_t tIdx, int edgeIdx) const;

    // Normale Berechnung
    Normal getTriangleNormal(size_t tIdx) const;

    /**
     * @brief Berechnet die Vertex-Normalen aus den Flächennormalen
     * right-hand rule and counterclockwise vertex winding
     * @param smooth Wenn true, werden die Normalen normiert (phong shading), sonst flat shading
     */
    void computeVertexNormals(bool smooth = true);







    // Ray-Triangle-Intersection über alle Dreiecke
    // nicht fertig and calculation(s) should probably be put into a different package
    bool intersect(const Ray& ray, HitInfo& hit) const;

    std::optional<Point3> hitTriangle(const Ray &ray, const Triangle &tri, const std::vector<Vertex> &vertices) const;

    // for later
    void setMaterial(size_t triangleIndex, const std::string& name);
    const Material* getMaterialForTriangle(size_t triangleIndex) const;
    void addMaterial(const Material& mat);


    // for debuging obj
    void setOriginalCounts(size_t posCount, size_t normCount);
    size_t getOriginalPositionCount() const;
    size_t getOriginalNormalCount() const;
    bool validate() const;
};

#endif
