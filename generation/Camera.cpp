#include "Camera.hpp"
#include <iostream>

// Statische Instanzzeiger initialisieren
Camera* Camera::instance = nullptr;

// Privater Konstruktor
Camera::Camera(Point3 p, Vector3 v, Vector3 up, const std::array<int, 2>& pixelcount, int pixeldensity)
    : eye(p), view(v.normalized()), width_pixels(pixelcount[0]), height_pixels(pixelcount[1]), pixelsize(1.0 / pixeldensity) {
    
    if (width_pixels >= height_pixels){
        distance = 1.2 * width_pixels * pixeldensity;
    } else{
        distance = 1.2 * height_pixels * pixeldensity;
    }
    
    // Create a stable coordinate system for the camera
    Vector3 w = view.flip().normalized(); // z-axis for camera
    Vector3 u = up.cross(w).normalized(); // x-axis for camera
    Vector3 v_cam = w.cross(u);           // y-axis for camera

    screen_center = eye + view * distance;
    pixel_horizontal = u * pixelsize;
    pixel_vertical = v_cam * pixelsize;
}

// Singleton-Zugriff
Camera* Camera::getInstance(Point3 p, Vector3 v, Vector3 up, const std::array<int, 2>& pixelcount, int pixeldensity) {
    if (instance) {
        destroy(); // Destroy old instance if it exists to create a new one
    }
    instance = new Camera(p, v, up, pixelcount, pixeldensity);
    return instance;
}

// Speicher freigeben
void Camera::destroy() {
    delete instance;
    instance = nullptr;
}

// Berechnung eines Pixel-Punkts
Point3 Camera::get_pixel(int x, int y) const {
    return screen_center 
        + pixel_horizontal * (x - width_pixels / 2)
        + pixel_vertical * (y - height_pixels / 2);
}

// Ray von Auge zu Pixel
Ray Camera::get_ray(int x, int y) const {
    return Ray(eye, (get_pixel(x, y) - eye));
}

// Position ausgeben
void Camera::printPosition() const {
    std::cout << "Camera Position: " << eye << "Camera Direction: " << view << '\n';
}
