#include "Camera.hpp"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Camera::Camera(Point3 lookfrom, Point3 lookat, Vector3 vup, double vfov, double aspect_ratio) {
    double theta = vfov * M_PI / 180.0; // Umrechnung von Grad in Radiant
    double h = tan(theta / 2.0);
    double viewport_height = 2.0 * h;
    double viewport_width = aspect_ratio * viewport_height;

    Vector3 w = (lookfrom - lookat).normalized(); // z-Achse der Kamera 
    Vector3 u = vup.cross(w).normalized();      // x-Achse der Kamera
    Vector3 v = w.cross(u);                     // y-Achse der Kamera

    origin = lookfrom;
    horizontal = u * viewport_width;
    vertical = v * viewport_height;
    
    lower_left_corner = origin - horizontal / 2.0 - vertical / 2.0 - w;
}

Camera Camera::create(Point3 lookfrom, Point3 lookat, Vector3 vup, double vfov, double aspect_ratio) {
    return Camera(lookfrom, lookat, vup, vfov, aspect_ratio);
}

Ray Camera::get_ray(double u, double v) const {
    return Ray(origin, lower_left_corner + horizontal * u + vertical * v - origin);
}
