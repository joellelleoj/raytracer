#include "Camera.hpp"
#include <iostream>

// Statische Instanzzeiger initialisieren
Camera* Camera::instance = nullptr;

// Privater Konstruktor
Camera::Camera(Point3 p, Vector3 v, const std::array<int, 2>& pixelcount, int pixeldensity)
    : eye(p), view(v.normalized()), width_pixels(pixelcount[0]), height_pixels(pixelcount[1]), pixelsize(1.0 / pixeldensity) {
    // Berechnung der Screen-Eigenschaften
    if (width_pixels >= height_pixels){
        distance = 1.2 * width_pixels * pixeldensity;
    } else{
        distance = 1.2 * height_pixels * pixeldensity;
    }
    screen_center = eye + view * distance;  // Annahme: screen_center ist direkt vor der Kamera
    pixel_horizontal = view.cross(Vector3(0, 1, 0)).normalized() * pixeldensity;
    pixel_vertical = pixel_horizontal.cross(view.flip()).normalized() * pixeldensity;
}

// Singleton-Zugriff
Camera* Camera::getInstance(Point3 p, Vector3 v, const std::array<int, 2>& pixelcount, int pixeldensity) {
    if (!instance) {
        instance = new Camera(p, v, pixelcount, pixeldensity);
    }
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
