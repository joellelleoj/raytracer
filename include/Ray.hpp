#ifndef RAY_H
#define RAY_H
#include "Vector.hpp"

/**
 * Linie definiert mit ein Startpunkt und eine Richtung
*/
class Ray {
    private:
        Point orig;
        Vector dir;
    public:
        Ray(const Point& origin, const Vector& direction) : orig(origin), dir(direction) {}

        const Point& origin() const  { return orig; }
        const Vector& direction() const { return dir; }

        Point at(double t) const {
            return orig + dir*t;
        }

  
};

#endif