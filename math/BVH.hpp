#ifndef BVH_HPP
#define BVH_HPP

#include "AABB.hpp"
#include "Ray.hpp" 
#include "HitInfo.hpp" 
#include "../geometry/Triangle.hpp" 
#include "../geometry/Vertex.hpp" 
#include "../geometry/Object.hpp"
#include <vector> 
#include <memory>
#include <optional>
#include <algorithm>
#include <limits>
#include <iostream>

#define MAX_TRIANGLES_IN_LEAF 8

struct BVH {
    AABB box;                            
    std::unique_ptr<BVH> left = nullptr; 
    std::unique_ptr<BVH> right = nullptr;
    std::vector<Triangle> triangles; 


    BVH() = default;
    BVH(const std::vector<Triangle>& tri) : triangles(tri) {}
    BVH(const AABB& b) : box(b) {}
    BVH(const AABB& b, const std::vector<Triangle>& tri) : box(b), triangles(tri) {}

    static std::unique_ptr<BVH> buildBVH(const std::vector<Triangle>& tris, const std::vector<Vertex>& verts) {
        AABB nodeBox;
        for (const auto& tri : tris) {
            nodeBox.expand(verts[tri.i0].position);
            nodeBox.expand(verts[tri.i1].position);
            nodeBox.expand(verts[tri.i2].position);
        }

        if (tris.empty()) {
            return nullptr;
        }
        if (tris.size() <= MAX_TRIANGLES_IN_LEAF) {
            return std::make_unique<BVH>(nodeBox, tris);
        }

        int axis = nodeBox.longestAxis();
        double splitPos = nodeBox.center().getComponent(axis);

        std::vector<Triangle> leftTris, rightTris;
        for (const auto& tri : tris) {
            double centroidCoord = (verts[tri.i0].position.getComponent(axis) +
                                    verts[tri.i1].position.getComponent(axis) +
                                    verts[tri.i2].position.getComponent(axis)) / 3.0;

            if (centroidCoord < splitPos) {
                leftTris.push_back(tri);
            } else {
                rightTris.push_back(tri);
            }
        }

        // Fallback, falls alle auf einer Seite landen
        if (leftTris.empty() || rightTris.empty()) {
            leftTris.clear();
            rightTris.clear();
            
            std::vector<Triangle> sortedTris = tris;
            std::sort(sortedTris.begin(), sortedTris.end(), [&](const Triangle& a, const Triangle& b) {
                double centroidA = (verts[a.i0].position.getComponent(axis) + verts[a.i1].position.getComponent(axis) + verts[a.i2].position.getComponent(axis)) / 3.0;
                double centroidB = (verts[b.i0].position.getComponent(axis) + verts[b.i1].position.getComponent(axis) + verts[b.i2].position.getComponent(axis)) / 3.0;
                return centroidA < centroidB;
            });

            size_t mid = sortedTris.size() / 2;
            leftTris.assign(sortedTris.begin(), sortedTris.begin() + mid);
            rightTris.assign(sortedTris.begin() + mid, sortedTris.end());

            if (leftTris.empty() && !rightTris.empty()) {
                leftTris.push_back(rightTris.back());
                rightTris.pop_back();
            } else if (rightTris.empty() && !leftTris.empty()) {
                rightTris.push_back(leftTris.back());
                leftTris.pop_back();
            }
            if (leftTris.empty() || rightTris.empty()) {
                return std::make_unique<BVH>(nodeBox, tris);
            }
        }

        auto node = std::make_unique<BVH>();
        node->box = nodeBox;
        node->left = buildBVH(leftTris, verts);
        node->right = buildBVH(rightTris, verts);
        return node;
    }

private:
    bool intersectTriangle(const Ray& ray, const Triangle& tri, const std::vector<Vertex>& verts, HitInfo& hit) const {
        const Point3& v0 = verts[tri.i0].position;
        const Point3& v1 = verts[tri.i1].position;
        const Point3& v2 = verts[tri.i2].position;

        Vector3 edge1 = v1 - v0;
        Vector3 edge2 = v2 - v0;
        Vector3 pvec = ray.direction.cross(edge2);
        double det = edge1.dot(pvec);

        if (std::abs(det) < 1e-8) return false;  // Ray parallel zum Dreieck

        double invDet = 1.0 / det;
        Vector3 tvec = ray.origin - v0; 
        double u = tvec.dot(pvec) * invDet;
        if (u < 0.0 || u > 1.0) return false;

        Vector3 qvec = tvec.cross(edge1); 
        double v = ray.direction.dot(qvec) * invDet;
        if (v < 0.0 || u + v > 1.0) return false;

        double t = edge2.dot(qvec) * invDet;
        if (t < 1e-8 || t >= hit.distance) return false;

        // Valid hit: Populate HitInfo
        hit.position = ray.at(t);
        hit.distance = t;
        hit.hit = true;

        // Flat shading normal: Use triangle face normal
        hit.normal = Normal((edge1.cross(edge2)).normalized());

        // Interpolate UV coordinates
        const Vector2& uv0 = verts[tri.i0].texcoord;
        const Vector2& uv1 = verts[tri.i1].texcoord;
        const Vector2& uv2 = verts[tri.i2].texcoord;
        hit.uv = uv0 * (1.0 - u - v) + uv1 * u + uv2 * v;

        // Store references to the original object and triangle index for material lookup
        hit.object = tri.parentObject;
        hit.originalTriangleIndex = tri.originalObjectTriangleIndex;

        return true;
    }

public:
    bool intersect(const Ray& ray, const std::vector<Vertex>& verts, HitInfo& hit) const {
        double t_enter_box, t_exit_box;
        if (!box.intersect(ray, t_enter_box, t_exit_box)) {
            return false;
        }

        if (t_enter_box >= hit.distance && hit.distance != std::numeric_limits<double>::max()) {
            return false;
        }

        if (!left && !right) {
            bool foundCloser = false;
            for (const auto& tri : triangles) {
                if (intersectTriangle(ray, tri, verts, hit)) {
                    foundCloser = true;
                }
            }
            return foundCloser; 
        }
        else {
            double t_left_child_enter = std::numeric_limits<double>::max();
            double t_right_child_enter = std::numeric_limits<double>::max();

            bool hit_left_box = (left) ? left->box.intersect(ray, t_left_child_enter, t_exit_box) : false;
            bool hit_right_box = (right) ? right->box.intersect(ray, t_right_child_enter, t_exit_box) : false;

            bool hit_something = false;

            if (hit_left_box && hit_right_box) {
                if (t_left_child_enter < t_right_child_enter) {
                    hit_something |= left->intersect(ray, verts, hit);
                    if (t_right_child_enter < hit.distance) {
                        hit_something |= right->intersect(ray, verts, hit);
                    }
                } else {
                    hit_something |= right->intersect(ray, verts, hit);
                    if (t_left_child_enter < hit.distance) {
                        hit_something |= left->intersect(ray, verts, hit);
                    }
                }
            } else if (hit_left_box) {
                hit_something |= left->intersect(ray, verts, hit);
            } else if (hit_right_box) {
                hit_something |= right->intersect(ray, verts, hit);
            }
            
            return hit_something;
        }
    }
};

#endif
