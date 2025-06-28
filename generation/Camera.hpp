#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <../math/Vector3.hpp>
#include <../math/Point3.hpp>
#include <../math/Ray.hpp>
#include <array>

class Camera {
private:
    static Camera* instance;
    Point3 eye;
    Vector3 view;
    double pixelsize;
    int width_pixels;
    int height_pixels;
    double distance;
    Vector3 pixel_vertical;
    Vector3 pixel_horizontal;
    Point3 screen_center;

    // Konstruktor privat – niemand kann `new Camera()` machen
    Camera(Point3 p, Vector3 v, Vector3 up, const std::array<int, 2>& pixelcount, int pixeldensity);

    // Kein Kopieren oder Zuweisen
    Camera(const Camera&) = delete;
    Camera& operator=(const Camera&) = delete;

public:
    static Camera* getInstance(Point3 p, Vector3 v, Vector3 up, const std::array<int, 2>& pixelcount, int pixeldensity);
    static void destroy();

    Point3 get_pixel(int x, int y) const;
    Ray get_ray(int x, int y) const;

    // Beispielmethode
    void printPosition() const;

    int get_width_pixels(){return width_pixels;}
    int get_height_pixels(){return height_pixels;}
};

#endif