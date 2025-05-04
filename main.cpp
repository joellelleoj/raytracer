#include "OBJLoader.hpp"
#include <filesystem>
#include <iostream>
#include <chrono>
#include "Scene.hpp"

int main() {
    try {
        Scene scene;
        std::string objPath = "test.obj";
        if (!std::filesystem::exists(objPath)) {
            objPath = "../test.obj";
            if (!std::filesystem::exists(objPath)) {
                throw std::runtime_error("Could not find 'test.obj' in current or parent directory.");
            }
        }

        std::cout << "Loading " << objPath << "...\n";

        // Ladezeit messen
        auto start = std::chrono::high_resolution_clock::now();
        std::unique_ptr<Object> obj = OBJLoader::load(objPath);
        auto end = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double> loadTime = end - start;
        std::cout << "Success! Loaded in " << loadTime.count() << " seconds\n";

        // In Szene einfügen
        scene.addObject(std::move(obj));
        const Object& loadedObj = *scene.getObjects().back();

        // Geometrie-Übersicht
        std::cout << "\n OBJ LOAD RESULT \n";
        std::cout << "Anzahl Positionen (v): " << loadedObj.getOriginalPositionCount() << "\n";
        std::cout << "Anzahl Normalen (vn): " << loadedObj.getOriginalNormalCount() << "\n";
        std::cout << "Anzahl Vertices (v+vn): " << loadedObj.getVertices().size() << "\n";

        // Zeige Vertices
        for (size_t i = 0; i < loadedObj.getVertices().size(); ++i) {
            const Vertex& v = loadedObj.getVertex(i);
            std::cout << "Vertex " << i << " --- Pos: " << v.position
                      << " | Norm: " << v.normal << "\n";
        }

        std::cout << "Anzahl Dreiecke (f): " << loadedObj.getTriangles().size() << "\n";

        // Zeige Dreiecke
        for (size_t i = 0; i < loadedObj.getTriangles().size(); ++i) {
            const Triangle& tri = loadedObj.getTriangle(i);
            std::cout << "Triangle " << i << " Index: "
                      << tri.i0 << ", " << tri.i1 << ", " << tri.i2 << "\n";
        }        

        // Raycasting-Test ...
        

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
