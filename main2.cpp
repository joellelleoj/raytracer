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
        // Kamera initialisieren
        // Zentrum ungefähr:
        Point3 center(-324, 249, -327);
        Camera* cam = Camera::getInstance(Point3(10, 10, 10), Vector3(-1, -1, -1), {1920,1080}, 60);

        // Lade das Couch-Objekt (inkl. zugehöriger .mtl falls im OBJ referenziert)
        std::string objPath = "../models/katana.obj";
        auto obj = OBJLoader::load(objPath);
        if (!obj) {
            std::cerr << "Fehler beim Laden von " << objPath << "\n";
            return 1;
        }
        scene.addLightsource(Point3(1000, 1000, 1000), 1000.0); // Beispiel-Lichtquelle
        scene.addObject(std::move(obj));
        scene.buildBVH();

        // Debug-Ausgabe: Anzahl der Dreiecke im ersten Objekt der Szene
        std::cout << "Dreiecke im Objekt: " << scene.getObjects()[0]->getTriangles().size() << std::endl;


        std::cout << "Couch-Objekt erfolgreich geladen und BVH gebaut!\n";
        render(cam, &scene);

    } catch (const std::exception& e) {
        std::cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }

    return 0;
}