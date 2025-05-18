#include "parser/DebugOBJ.hpp"
#include "geometry/Scene.hpp"
#include "generation/Camera.hpp"
#include "generation/Generation.hpp"

int main() {
    Scene scene;
    Camera* cam = Camera::getInstance(Point3(50,0,0), Vector3(-1,0,0), {1920,1080}, 90);
    try {
        std::string path = "../../test.obj";        //hier gegebenenfalls einen andren Pfad reinschreiben
        debugOBJLoader(path, &scene);
        render(cam, &scene);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }
}