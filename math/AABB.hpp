#ifndef AABB_HPP
#define AABB_HPP

#include "Vector3.hpp"
#include "Point3.hpp"
#include "Ray.hpp"
#include <algorithm>
#include <cfloat>
#include <limits>

/**
 * @brief Axis-Aligned Bounding Box (AABB) für 3D-Geometrie.
 *
 * Die AABB wird durch zwei Punkte (min, max) beschrieben und kann
 * für Bounding-Volume-Hierarchien, Kollisionsabfragen und Raytracing verwendet werden.
 */
struct AABB {
    Point3 min; // Minimaler Eckpunkt der Box
    Point3 max; // Maximaler Eckpunkt der Box

    AABB() :
        min(std::numeric_limits<double>::max(), std::numeric_limits<double>::max(), std::numeric_limits<double>::max()),
        max(std::numeric_limits<double>::lowest(), std::numeric_limits<double>::lowest(), std::numeric_limits<double>::lowest())
    {}

    // Parameterized constructor.
    AABB(const Point3& pMin, const Point3& pMax) : min(pMin), max(pMax) {}

    /**
     * @brief Erweitert die Box so, dass der Punkt enthalten ist.
     * @param point Punkt, der eingeschlossen werden soll.
     */
    void expand(const Point3& point) {
        min.x = std::min(min.x, point.x);
        min.y = std::min(min.y, point.y);
        min.z = std::min(min.z, point.z);

        max.x = std::max(max.x, point.x);
        max.y = std::max(max.y, point.y);
        max.z = std::max(max.z, point.z);
    }

    /**
     * @brief Erweitert die Box so, dass eine weitere Box enthalten ist.
     * @param box Weitere AABB, die eingeschlossen werden soll.
     */
    void expand(const AABB& box) {
        expand(box.min);
        expand(box.max);
    }

    Point3 center() const {
        return (min + max) * 0.5; 
    }

    int longestAxis() const {
        Vector3 diagonal = max - min;
        if (diagonal.x > diagonal.y && diagonal.x > diagonal.z) {
            return 0; // X-axis is longest
        } else if (diagonal.y > diagonal.z) {
            return 1; // Y-axis is longest
        } else {
            return 2; // Z-axis is longest
        }
    }

    bool intersect(const Ray& ray, double& t_enter, double& t_exit) const {
        t_enter = 0.0;
        t_exit = std::numeric_limits<double>::max();

        for (int i = 0; i < 3; ++i) {
            double invD = 1.0 / ray.direction.getComponent(i);            
            double t0 = (min.getComponent(i) - ray.origin.getComponent(i)) * invD;
            double t1 = (max.getComponent(i) - ray.origin.getComponent(i)) * invD;

            if (invD < 0.0) std::swap(t0, t1);

            t_enter = std::max(t0, t_enter);
            t_exit = std::min(t1, t_exit);

            if (t_enter > t_exit) return false;
        }
        
        return t_exit > 0;
    }
};

#endif
