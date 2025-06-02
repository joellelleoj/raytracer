#ifndef SCENE_H
#define SCENE_H
#include <vector>
#include <memory>
#include "BVH.hpp"
#include "Object.hpp"

/**
 * @brief Szene mit Liste von Objekten.
 */
class Scene {
public:
    std::vector<std::unique_ptr<Object>> objects; 
    std::unique_ptr<BVH> root = nullptr;

    Scene() = default;

    void addObject(std::unique_ptr<Object> obj) {
        objects.push_back(std::move(obj));
    }

    const std::vector<std::unique_ptr<Object>>& getObjects() const {
        return objects;
    }

    void buildBVH() {
        std::vector<Triangle> allTriangles;
        std::vector<Vertex> allVertices;

        // Aktuell: pro Objekt BVH bauen oder global?
        // Hier: globaler BVH über alle Objekte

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
        root = std::unique_ptr<BVH>(BVH::buildBVH(allTriangles, allVertices));
    }
};

#endif 