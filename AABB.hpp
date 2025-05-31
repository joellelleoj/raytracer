#include "Vector.hpp"
#include <algorithm>
#include <cfloat>


struct AABB {
    Vector min;
    Vector max;

    AABB() {
        // Start mit extremer Box, die sich bei expand() korrekt "einrollt"
        min = Vector(DBL_MAX, DBL_MAX, DBL_MAX);
        max = Vector(-DBL_MAX, -DBL_MAX, -DBL_MAX);
    }

    void expand(const Vector& point) {
        min.e[0] = std::min(min.e[0], point.e[0]);
        min.e[1] = std::min(min.e[1], point.e[1]);
        min.e[2] = std::min(min.e[2], point.e[2]);

        max.e[0] = std::max(max.e[0], point.e[0]);
        max.e[1] = std::max(max.e[1], point.e[1]);
        max.e[2] = std::max(max.e[2], point.e[2]);
    }

    void expand(const AABB& box){
        expand(box.min);
        expand(box.max);
    }

    double centerX(){
        return (max.e[0] + min.e[0]) / 2;
    }

    bool contains(const Vector& point) const {
        return (
            point.e[0] >= min.e[0] && point.e[0] <= max.e[0] &&
            point.e[1] >= min.e[1] && point.e[1] <= max.e[1] &&
            point.e[2] >= min.e[2] && point.e[2] <= max.e[2]
        );
    }
};
