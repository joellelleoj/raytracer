#pragma once
#include "Vector3.hpp"
#include "Point3.hpp"
#include "Ray.hpp"
#include <algorithm>
#include <cfloat>

/**
 * @brief Axis-Aligned Bounding Box (AABB) für 3D-Geometrie.
 *
 * Die AABB wird durch zwei Punkte (min, max) beschrieben und kann
 * für Bounding-Volume-Hierarchien, Kollisionsabfragen und Raytracing verwendet werden.
 */
struct AABB {
    Vector3 min; // Minimaler Eckpunkt der Box
    Vector3 max; // Maximaler Eckpunkt der Box

    AABB() {
        min = Vector3(DBL_MAX, DBL_MAX, DBL_MAX);
        max = Vector3(-DBL_MAX, -DBL_MAX, -DBL_MAX);
    }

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
     * @brief Erweitert die Box so, dass der Vektor enthalten ist.
     * @param v Vektor, der eingeschlossen werden soll.
     */
    void expand(const Vector3& v) {
        min.x = std::min(min.x, v.x);
        min.y = std::min(min.y, v.y);
        min.z = std::min(min.z, v.z);

        max.x = std::max(max.x, v.x);
        max.y = std::max(max.y, v.y);
        max.z = std::max(max.z, v.z);
    }

    /**
     * @brief Erweitert die Box so, dass eine weitere Box enthalten ist.
     * @param box Weitere AABB, die eingeschlossen werden soll.
     */
    void expand(const AABB& box) {
        expand(box.min);
        expand(box.max);
    }

    /**
     * @brief Gibt die X-Koordinate des Box-Zentrums zurück.
     * @return Mittelpunkt in X-Richtung.
     */
    double centerX() const {
        return (max.x + min.x) / 2.0;
    }

    /**
     * @brief Prüft, ob ein Strahl die Box schneidet.
     * @param ray Der zu prüfende Strahl.
     * @return true, wenn der Strahl die Box trifft, sonst false.
     */
    bool intersect(const Ray& ray) const {
        double tmin = -std::numeric_limits<double>::infinity();
        double tmax = std::numeric_limits<double>::infinity();

        // Für jede Achse prüfen
        for (int i = 0; i < 3; ++i) {
            double origin, dir, minB, maxB;
            if (i == 0) { origin = ray.origin.x; dir = ray.direction.x; minB = min.x; maxB = max.x; }
            if (i == 1) { origin = ray.origin.y; dir = ray.direction.y; minB = min.y; maxB = max.y; }
            if (i == 2) { origin = ray.origin.z; dir = ray.direction.z; minB = min.z; maxB = max.z; }

            if (std::abs(dir) < 1e-8) {
                // Ray ist parallel zur Achse
                if (origin < minB || origin > maxB)
                    return false;
            } else {
                double invD = 1.0 / dir;
                double t0 = (minB - origin) * invD;
                double t1 = (maxB - origin) * invD;
                if (t0 > t1) std::swap(t0, t1);
                tmin = std::max(tmin, t0);
                tmax = std::min(tmax, t1);
                if (tmax < tmin)
                    return false;
            }
        }
        return tmax >= std::max(0.0, tmin);
    }
};