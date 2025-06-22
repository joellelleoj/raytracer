#ifndef SCENE_H
#define SCENE_H
#include <vector>
#include <memory>
#include <iostream> // Für std::cout
#include "../math/BVH.hpp"
#include "Object.hpp"


/**
 * @brief Szene mit Liste von Objekten.
 */
class Scene {
public:
    std::vector<std::unique_ptr<Object>> objects; 
    std::unique_ptr<BVH> root = nullptr;
    std::vector<Vertex> allVertices; // globales Vertex-Array für BVH
    Point3 lightSource; // Beispiel-Lichtquelle, kann erweitert werden

    Scene() = default;

    void addObject(std::unique_ptr<Object> obj) {
        objects.push_back(std::move(obj));
    }

    const std::vector<std::unique_ptr<Object>>& getObjects() const {
        return objects;
    }

    void addLightsource(const Point3& position, float intensity) {
        lightSource = position;
        // Hier könnte man auch eine Liste von Lichtquellen führen
    }

    void buildBVH() {
        std::vector<Triangle> allTriangles;
        allVertices.clear();

        size_t vertexOffset = 0;
        for (const auto& obj : objects) {
            const auto& verts = obj->getVertices();
            const auto& tris = obj->getTriangles();

            // Füge Vertices hinzu
            allVertices.insert(allVertices.end(), verts.begin(), verts.end());

            // Triangle-Indizes anpassen (wegen globalem Vertex-Array)
            for (const auto& tri : tris) {
                Triangle t = tri;
                t.i0 += vertexOffset;
                t.i1 += vertexOffset;
                t.i2 += vertexOffset;
                allTriangles.push_back(t);
            }

            vertexOffset += verts.size();
        }

        // BVH bauen
        root = BVH::buildBVH(allTriangles, allVertices);
    }

    // Ray-Szene-Intersection: gibt true zurück, wenn ein Objekt getroffen wurde
    bool intersect(const Ray& ray, HitInfo& hit) const {
        if (!root) return false;
        return root->intersect(ray, allVertices, hit);
    }
};

#endif
