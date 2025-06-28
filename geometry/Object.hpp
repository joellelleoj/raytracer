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

    // Geometrie (in vektor-datenstruktur) hinzugügen
    size_t addVertex(const Vertex& v);
    void addTriangle(size_t i0, size_t i1, size_t i2, unsigned int smoothingGroup);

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
     */
    void computeVertexNormals();


    void setMaterial(size_t triangleIndex, const std::string& name); // Assigns a material by name to a specific triangle
    const Material* getMaterialForTriangle(size_t triangleIndex) const; // Retrieves the Material associated with a specific triangle
    void addMaterial(const Material& mat); // Adds a Material definition to the object's material library
    void setName(const std::string &newName);
    const std::string &getName() const;
    void computeTangentsAndBitangents();
};

#endif
