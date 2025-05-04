#ifndef OBJECT_H
#define OBJECT_H
#include <vector>
#include <limits>
#include <stdexcept>
#include "Ray.hpp"
#include "Vector.hpp"
#include "Vertex.hpp"
#include "Triangle.hpp"

/**
 * @brief Repräsentiert ein geometrisches Objekt als Indexed Triangle Mesh.
 * 
 * Besteht aus einer Liste von Vertices (Punkte mit Attributen) und 
 * Dreiecken (Index-Tupel auf die Vertices)
 */
class Object {
private:
    size_t originalPositionCount = 0;
    size_t originalNormalCount = 0;
  
protected:
    std::vector<Vertex> vertices;
    std::vector<Triangle> triangles;

public:

    /**
     * @brief Fügt einen neuen Vertex hinzu.
     * @param vertex Der zu speichernde Vertex
     * @return Der Index des eingefügten Vertex
     */
    size_t addVertex(const Vertex& vertex) {
        vertices.push_back(vertex);
        return vertices.size() - 1; 
    }

    /**
     * @brief Fügt ein Dreieck hinzu.
     * @param tri Das Dreieck als Index-Tupel
     */
    void addTriangle(const Triangle& tri) {
        triangles.push_back(tri);
    }
    
    /**
     * @brief Gibt eine Kante eines Dreiecks zurück.
     * @param triIdx Index des Dreiecks
     * @param edgeNum Nummer der Kante (0, 1, 2)
     * @return Der Richtungsvektor der Kante
     */
    Vector getEdge(size_t triIdx, int edgeNum) const {
       const Triangle& tri = getTriangle(triIdx);
        switch (edgeNum) {
            case 0: return getVertex(tri.i1).position - getVertex(tri.i0).position;
            case 1: return getVertex(tri.i2).position - getVertex(tri.i1).position;
            case 2: return getVertex(tri.i0).position - getVertex(tri.i2).position;
            default: throw std::out_of_range("Invalid edge number");
        }
    }

    /**
     * @brief Berechnet die Normale einer Dreiecksfläche.
     * @param triIdx Index des Dreiecks
     * @return Die normalisierte Flächennormale
     */
    Vector getFaceNormal(size_t triIdx) const {
        const Triangle& tri = getTriangle(triIdx);
        Vector edge1 = getEdge(triIdx, 0);
        Vector edge2 = getEdge(triIdx, 1);
        return edge1.cross(edge2).normalize();
    }

    /**
     * @brief Berechnet die Vertex-Normalen aus den Flächennormalen.
     * @param smooth Wenn true, werden die Normalen gemittelt (glatte Schattierung)
     */
    void computeNormals(bool smooth = true) {
        for (auto& v : vertices) v.normal = Vector();
        for (size_t i = 0; i < triangles.size(); ++i) {
            Vector faceNormal = getFaceNormal(i);
            const Triangle& tri = getTriangle(i);
            getVertex(tri.i0).normal += faceNormal;
            getVertex(tri.i1).normal += faceNormal;
            getVertex(tri.i2).normal += faceNormal;
        }

        if (smooth) {
            for (auto& v : vertices) v.normal.normalize();
        }
    }

     /**
     * @brief Ray-Triangle Intersection (Möller–Trumbore Algorithmus).
     * @param ray Der Strahl
     * @param t Ausgabewert: Abstand zur getroffenen Fläche
     * @return true, wenn ein Schnittpunkt gefunden wurde
     */
    bool intersect(const Ray& ray, double& t) const {
        bool hit = false;
        t = std::numeric_limits<double>::max();
        
        for (const auto& tri : triangles) {
            const Vertex& v0 = getVertex(tri.i0);
            const Vertex& v1 = getVertex(tri.i1);
            const Vertex& v2 = getVertex(tri.i2);

            Vector edge1 = v1.position - v0.position;
            Vector edge2 = v2.position - v0.position;
            Vector h = ray.direction().cross(edge2);
            double a = dot(edge1, h);

            if (a > -0.00001 && a < 0.00001)
                continue; // parallel

            double f = 1.0 / a;
            Vector s = ray.origin() - v0.position;
            double u = f * dot(s, h);

            if (u < 0.0 || u > 1.0)
                continue;

            Vector q = s.cross(edge1);
            double v = f * dot(ray.direction(), q);

            if (v < 0.0 || u + v > 1.0)
                continue;

            double current_t = f * dot(edge2, q);
            if (current_t > 0.00001 && current_t < t) {
                t = current_t;
                hit = true;
            }
        }
        return hit;
    }

    void setOriginalCounts(size_t posCount, size_t normCount) {
        originalPositionCount = posCount;
        originalNormalCount = normCount;
    }

    size_t getOriginalPositionCount() const { return originalPositionCount; }
    size_t getOriginalNormalCount() const { return originalNormalCount; }
    
    // Getters
    // const getter for read-only acces (rendering)
    // non-const getter for modification (editing vertex positions)
    const Vertex& getVertex(size_t index) const { return vertices.at(index); }
    Vertex& getVertex(size_t index)             { return vertices.at(index); }
 
    const Triangle& getTriangle(size_t index) const { return triangles.at(index); }
    Triangle& getTriangle(size_t index)             { return triangles.at(index); }
    
    const std::vector<Vertex>& getVertices() const { return vertices; }
    const std::vector<Triangle>& getTriangles() const { return triangles; }
};

#endif