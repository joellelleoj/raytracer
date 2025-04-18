#include "Vector.hpp"

class Camera {
    private:
        static Camera* instance;
        Point p;
    
        // Konstruktor privat – niemand kann `new Camera()` machen
        Camera(double x = 0, double y = 0, double z = 0) : p{x, y, z} {}
    
    public:
        static Camera* getInstance(double x = 0, double y = 0, double z = 0) {
            if (instance != nullptr) delete instance;
            instance = new Camera(x, y, z);
            return instance;
        }
    
        static void destroy() {
            delete instance;
            instance = nullptr;
        }
    
        // Beispielmethode
        void printPosition() const {
            std::cout << "Camera Position: " << p.e[0] << ", " << p.e[1] << ", " << p.e[2] << '\n';
        }
    };
    
    // Initialisierung
    Camera* Camera::instance = nullptr;
    