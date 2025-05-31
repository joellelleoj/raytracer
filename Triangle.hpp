#include <iostream>
#include <cmath>
#include "Vector.hpp"

struct Triangle{
    Vector v0, v1, v2;
    Triangle(const Vector& a, const Vector& b, const Vector& c) : v0(a), v1(b), v2(c) {}

    Vector edge10() const {return v1 - v0;}
    Vector edge21() const {return v2 - v1;}
    Vector edge20() const {return v2 - v0;}

    Vector normal() const { return edge10().cross(edge21()).normalize();}

    double centerX() const { return (v0.e[0] + v1.e[0] + v2.e[0]) * (1/3);}
};

std::ostream& operator<<(std::ostream& os, const Triangle& t) {
    os << "Vektor 1:" << t.v0.e[0] << ", " << t.v0.e[1] << ", " << t.v0.e[2] << "\n"
        << "Vektor 2:" << t.v1.e[0] << ", " << t.v1.e[1] << ", " << t.v1.e[2] << "\n"
        << "Vektor 3:" << t.v2.e[0] << ", " << t.v2.e[1] << ", " << t.v2.e[2] << "\n";
    return os;
}