#include "OBJLoader.hpp"
#include "../geometry/Scene.hpp"
#include "../geometry/Object.hpp"
#include "Algorithm.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <chrono>
#include <filesystem>
#include <chrono>
#include <optional>
#include "../math/Ray.hpp"


void debugPrintLoadedObject(const Object& obj) {
    std::cout << "\n[DEBUG] Loaded Geometry Overview:\n";
    std::cout << "Vertices: " << obj.getVertices().size() << "\n";
    std::cout << "Triangles: " << obj.getTriangles().size() << "\n";
    std::cout << "Anzahl Positionen (v): " << obj.getOriginalPositionCount() << "\n";
    std::cout << "Anzahl Normalen (vn): " << obj.getOriginalNormalCount() << "\n";

    std::cout << "== All Vertices ==\n";
    for (size_t i = 0; i < obj.getVertices().size(); ++i) {
        const Vertex& v = obj.getVertex(i);
        const auto& n = obj.getVertex(i).normal.asVector();
        std::cout << "  [" << i << "] Pos: " << v.position << "| Normal Length = " << n.length() << " | Normal: " << n << "\n";
    }

    std::cout << "\n== All Triangles ==\n";
    for (size_t i = 0; i < obj.getTriangles().size(); ++i) {
        const Triangle& tri = obj.getTriangle(i);
        std::cout << "  Triangle " << i << ": (" << tri.i0 << ", " << tri.i1 << ", " << tri.i2 << ")";
        if (const Material* mat = obj.getMaterialForTriangle(i)) {
            std::cout << " | Material: " << mat->name;
        }
        std::cout << "\n";

        Normal n = obj.getTriangleNormal(i);
        std::cout << "    Triangle[" << i << "] Normal Length = " << n.asVector().length() << " | Normal: " << n << "\n";    }

    std::cout << "\n== Materials in Object ==\n";
    for (size_t t = 0; t < obj.getTriangles().size(); ++t) {
        const Material* m = obj.getMaterialForTriangle(t);
        if (m)
            std::cout << "  Triangle[" << t << "] Material: " << m->name << "\n";
    }

    std::cout << "\n== Ray Intersection Test ==\n";

    //Ray ray(Point3(0, 0, -5), Vector3(0, 0, 1));
    Ray ray(Point3(-10, -10, -10), Vector3(-1, -1, -1).normalized());


    HitInfo hit;
    if (obj.intersect(ray, hit)) {
        std::cout << "Hit! \n";
        std::cout << "  Hit position : " << hit.position << "\n";
        std::cout << "  Distance     : " << hit.distance << "\n";
        std::cout << "  Normal       : " << hit.normal << "\n";
        if (hit.object) std::cout << "  Object hit   : " << hit.object << "\n";
    } else {
        std::cout << "No hit \n";
    }
    const Triangle& tri = obj.getTriangle(0);
    std::optional<Point3> pt = obj.hitTriangle(ray, tri, obj.getVertices());
    if (pt) {
    std::cout << "Hit triangle at: " << *pt << "\n";
}

}

void debugOBJLoader(const std::string& path) {
    using namespace std::chrono;

    if (!std::filesystem::exists(path)) {
        throw std::runtime_error("OBJ file not found: " + path);
    }

    std::cout << "[INFO] Loading OBJ file: " << path << "\n";
    // Ladezeit Messung
    auto start = std::chrono::high_resolution_clock::now();
    std::unique_ptr<Object> obj = OBJLoader::load(path);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> loadTime = end - start;
    std::cout << "Success! Loaded in " << loadTime.count() << " seconds\n";

    Scene scene;
    scene.addObject(std::move(obj));
    const Object& loadedObj = *scene.getObjects().back();
    debugPrintLoadedObject(loadedObj);

}



