#pragma once
#include "AABB.hpp"
#include "Ray.hpp" 
#include "HitInfo.hpp" 
#include "../geometry/Triangle.hpp"
#include "../geometry/Vertex.hpp"
#include <vector>
#include <memory>
#include <optional>

#define MAX_TRIANGLES 8

struct BVH {
    AABB box;
    std::unique_ptr<BVH> left;
    std::unique_ptr<BVH> right;
    std::vector<Triangle> triangles;

    BVH() : box(AABB()) {}
    BVH(const std::vector<Triangle>& tri) : box(AABB()), triangles(tri) {}
    BVH(const AABB& b) : box(b) {}
    BVH(const AABB& b, const std::vector<Triangle>& tri) : box(b), triangles(tri) {}

    static std::unique_ptr<BVH> buildBVH(const std::vector<Triangle>& tris, const std::vector<Vertex>& verts) {
        AABB nodeBox;
        for (const auto& tri : tris) {
            nodeBox.expand(verts[tri.i0].position);
            nodeBox.expand(verts[tri.i1].position);
            nodeBox.expand(verts[tri.i2].position);
        }

        if (tris.size() <= MAX_TRIANGLES) {
            return std::make_unique<BVH>(nodeBox, tris);
        }

        // Split nach X-Mittelwert
        double splitPos = nodeBox.centerX();

        std::vector<Triangle> leftTris, rightTris;
        for (const auto& tri : tris) {
            double centerX =
                (verts[tri.i0].position.x +
                 verts[tri.i1].position.x +
                 verts[tri.i2].position.x) / 3.0;

            if (centerX < splitPos)
                leftTris.push_back(tri);
            else
                rightTris.push_back(tri);
        }

        // Fallback, falls alle auf einer Seite landen
        if (leftTris.empty() || rightTris.empty()) {
            size_t mid = tris.size() / 2;
            leftTris.assign(tris.begin(), tris.begin() + mid);
            rightTris.assign(tris.begin() + mid, tris.end());
        }

        auto node = std::make_unique<BVH>();
        node->box = nodeBox;
        node->left = buildBVH(leftTris, verts);
        node->right = buildBVH(rightTris, verts);
        return node;
    }

    std::optional<Point3> hitTriangle(const Ray& ray, const Triangle& tri, const std::vector<Vertex>& verts) const {
        const auto& v0 = verts[tri.i0].position;
        const auto& v1 = verts[tri.i1].position;
        const auto& v2 = verts[tri.i2].position;

        Vector3 edge1 = v1 - v0;
        Vector3 edge2 = v2 - v0;
        Vector3 h = ray.direction.cross(edge2);
        double a = edge1.dot(h);

        if (std::abs(a) < 1e-8) return std::nullopt; // Ray parallel zum Dreieck

        double f = 1.0 / a;
        Vector3 s = ray.origin - v0;
        double u = f * s.dot(h);
        if (u < 0.0 || u > 1.0) return std::nullopt;

        Vector3 q = s.cross(edge1);
        double v = f * ray.direction.dot(q);
        if (v < 0.0 || u + v > 1.0) return std::nullopt;

        double t = f * edge2.dot(q);
        if (t > 1e-8) { // Schnittpunkt vor dem Ray-Start
            return ray.origin + ray.direction * t;
        }
        return std::optional<Point3>(ray.origin + ray.direction * t);
    }

     bool intersect(const Ray& ray, const std::vector<Vertex>& verts, HitInfo& hit) const {
        // Prüfe, ob Ray die Box trifft
        if (!box.intersect(ray)) {
            //std::cerr << "[BVH] Ray does not intersect bounding box.\n";
            return false;
        }

        // std::cout << "[BVH] Ray intersects bounding box: " << box.min << " to " << box.max << "\n";

        bool found = false;
        if (!left && !right) {
            // Blatt: Teste alle Dreiecke
            for (const auto& tri : triangles) {
                auto p = hitTriangle(ray, tri, verts);
                if (p) {
                    double dist = (ray.origin - *p).length();
                    if (dist < hit.distance) {
                        hit.position = *p;
                        hit.distance = dist;
                        hit.hit = true;
                        found = true;
                    }
                }
            }
        } else {
            // Rekursiv Kinder prüfen
            if (left)  found |= left->intersect(ray, verts, hit);
            if (right) found |= right->intersect(ray, verts, hit);
        }
        return found;
    }
};


