#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "../math/Vector3.hpp"
#include "../math/Point3.hpp"
#include "../math/Ray.hpp"

class Camera {
private:
    Point3 origin;
    Point3 lower_left_corner;
    Vector3 horizontal;
    Vector3 vertical;

    Camera(Point3 lookfrom, Point3 lookat, Vector3 vup, double vfov, double aspect_ratio);

public:
    static Camera create(Point3 lookfrom, Point3 lookat, Vector3 vup, double vfov, double aspect_ratio);

    Ray get_ray(double u, double v) const;

    int width_pixels;
    int height_pixels;
};

#endif
