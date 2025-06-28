#ifndef SCENE_HPP
#define SCENE_HPP
#include "../math/Point3.hpp"

/**
 * @brief Represents a point light source in the scene.
 */
struct Light {
    Point3 position;
    float intensity;

    Light(const Point3& pos, float i) : position(pos), intensity(i) {}
};

#endif