#include <iostream>
#include "geometry/Scene.hpp"
#include "parser/OBJLoader.hpp"
#include "generation/Camera.hpp"
#include "math/Point3.hpp"
#include "generation/Generation.hpp"
#include "math/Vector3.hpp"

int main() {
    Scene scene;

    try {
        // 1. Define where the camera is.
        Point3 eye_position(90000, 90000, 90000);

        // 2. Define the point in the world you want to look at.
        Point3 target_point(0, 0, 0);

        // 3. Define the "up" direction for the world. (0,1,0) is almost always correct.
        Vector3 world_up(0, -1, 0);

        // Calculate the view direction vector
        Vector3 view_direction = (target_point - eye_position).normalized();
        
        // Create the camera
        Camera* cam = Camera::getInstance(eye_position, view_direction, world_up, {1920, 1080}, 60);

        // Add multiple light sources to the scene
        scene.addLight(Light(Point3(100, 100, 100), 10000.0f));
        scene.addLight(Light(Point3(-100, 100, 100), 8000.0f));

        // Lade das Couch-Objekt (inkl. zugehöriger .mtl falls im OBJ referenziert)
        std::string models_dir = std::filesystem::path(__FILE__).parent_path().string() + "/models";
        auto obj = OBJLoader::load("indoor plant_02.obj", models_dir);
        if (!obj) {
            std::cerr << "Fehler beim Laden des OBjekts\n";
            return 1;
        }
        scene.addObject(std::move(obj));
        scene.buildBVH();

        // Debug-Ausgabe: Anzahl der Dreiecke im ersten Objekt der Szene
        std::cout << "Dreiecke im Objekt: " << scene.getObjects()[0]->getTriangles().size() << std::endl;


        std::cout << "Objekt erfolgreich geladen und BVH gebaut!\n";
        render(cam, &scene);

    } catch (const std::exception& e) {
        std::cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }

    return 0;
}