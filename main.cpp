#include <iostream>
#include "geometry/Scene.hpp"
#include "parser/OBJLoader.hpp"
#include "generation/Camera.hpp"
#include "math/Point3.hpp"
#include "generation/Generation.hpp"
#include "math/Vector3.hpp"
#include "math/AABB.hpp"

int main() {
    Scene scene;

    try {
        std::string models_dir = std::filesystem::path(__FILE__).parent_path().string() + "/models";
        auto obj = OBJLoader::load("wooden watch tower2.obj", models_dir);
        if (!obj) {
            std::cerr << "Fehler beim Laden des Objekts\n";
            return 1;
        }

        AABB object_bounds = obj->getBoundingBox();
        Point3 object_center = object_bounds.center();
        double object_size = (object_bounds.max - object_bounds.min).length();

        Point3 target_point = object_center;

        Vector3 view_direction_unnormalized(1.0, 0.7, 1.5);
        Point3 eye_position = target_point + view_direction_unnormalized.normalized() * object_size * 1.2;

        Vector3 world_up(0, 1, 0);
        
        int width = 1920;
        int height = 1080;
        Camera cam = Camera::create(eye_position, target_point, world_up, 45.0, (double)width / height);
        cam.width_pixels = width;
        cam.height_pixels = height;

        scene.addLight(Light(target_point + Vector3(object_size, object_size, object_size), 200.0f));
        scene.addLight(Light(target_point + Vector3(-object_size, object_size * 0.8, object_size), 200.0f));
        
        scene.addObject(std::move(obj));
        scene.buildBVH();

        std::cout << "Objekt erfolgreich geladen und BVH gebaut!\n";
        std::cout << "Objektzentrum: " << object_center << ", Größe: " << object_size << std::endl;
        std::cout << "Kameraposition: " << eye_position << std::endl;

        render(&cam, &scene);

    } catch (const std::exception& e) {
        std::cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }

    return 0;
}
