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
    for (const auto& obj_ptr : objects) {
        const auto& verts = obj_ptr->getVertices();
        const auto& tris = obj_ptr->getTriangles();

        // Füge Vertices hinzu
        allVertices.insert(allVertices.end(), verts.begin(), verts.end());

        // Triangle-Indizes anpassen (wegen globalem Vertex-Array)
        for (size_t localTriIdx = 0; localTriIdx < tris.size(); ++localTriIdx) {
            const Triangle& originalTri = tris[localTriIdx];
            Triangle t(originalTri.i0 + vertexOffset,
                       originalTri.i1 + vertexOffset,
                       originalTri.i2 + vertexOffset,
                       originalTri.smoothingGroup,
                       obj_ptr.get(),
                       localTriIdx);
            allTriangles.push_back(t);
        }

        vertexOffset += verts.size();
    }

    // BVH bauen
    root = BVH::buildBVH(allTriangles, allVertices);
    std::cout << "[Scene] BVH built with " << allTriangles.size() << " triangles.\n"; // Debug print
}
    // Ray-Szene-Intersection: gibt true zurück, wenn ein Objekt getroffen wurde
    bool intersect(const Ray& ray, HitInfo& hit) const {
        if (!root) return false;
        return root->intersect(ray, allVertices, hit);
    }
};

#endif
