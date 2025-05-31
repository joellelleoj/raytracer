#include <cmath>
#include <iostream>

struct Vector{
    double e[3];

    Vector() : e{0,0,0} {}
    Vector(double x, double y, double z) : e{x,y,z}{}

    //Operationen auf den Vektoren
    Vector& operator+=(const Vector& v) {
        e[0] += v.e[0];
        e[1] += v.e[1];
        e[2] += v.e[2];
        return *this;
    }

    Vector& operator-=(const Vector& v) {
        e[0] -= v.e[0];
        e[1] -= v.e[1];
        e[2] -= v.e[2];
        return *this;
    }

    Vector& operator*=(double t) {
        e[0] *= t;
        e[1] *= t;
        e[2] *= t;
        return *this;
    }

    Vector& operator/=(double t) {
        return *this *= 1/t;
    }

    bool operator==(const Vector& v) {
        if( e[0] == v.e[0] && e[1] == v.e[1] && e[2] == v.e[2]){
            return true;
        }
        return false;
    }

    //Operationen zwischen den Vektoren
    Vector operator-(const Vector& v) const {
        return Vector(e[0] - v.e[0], e[1] - v.e[1], e[2] - v.e[2]);
    }   
    
    Vector operator+(const Vector& v) const {
        return Vector(e[0] + v.e[0], e[1] + v.e[1], e[2] + v.e[2]);
    }

    Vector operator*(double t) const {
        return Vector(e[0] * t, e[1] * t, e[2] * t);
    }

    Vector operator*(int t) const {
        return Vector(e[0] * t, e[1] * t, e[2] * t);
    }

    Vector operator/(int t) const {
        return Vector(e[0] / t, e[1] / t, e[2] / t);
    }

    Vector operator/(double t) const {
        return Vector(e[0] / t, e[1] / t, e[2] / t);
    }



    Vector cross(const Vector& v) const {   //Kreuzprodukt
        return Vector(
            e[1] * v.e[2] - e[2] * v.e[1],
            e[2] * v.e[0] - e[0] * v.e[2],
            e[0] * v.e[1] - e[1] * v.e[0]
        );
    }

    Vector& normalize(){    //Norm
        double len = this->length();
        if (len != 0.0) {
            e[0] /= len;
            e[1] /= len;
            e[2] /= len;
        }
        return *this;
    }

    double length() const {
        return std::sqrt(e[0]*e[0] + e[1]*e[1] + e[2]*e[2]);
    }

};

using Point = Vector;

//Skalarprodukt
double dot(const Vector& a, const Vector& b) {
    return a.e[0]*b.e[0] + a.e[1]*b.e[1] + a.e[2]*b.e[2];
}

std::ostream& operator<<(std::ostream& os, const Vector& v) {
    os << "(" << v.e[0] << ", " << v.e[1] << ", " << v.e[2] << ")";
    return os;
}

