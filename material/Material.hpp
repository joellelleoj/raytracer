#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include "Color.hpp"
#include <string>

/**
 * @brief Represents material parameters from an MTL file
 */
struct Material {
    std::string name;

    Color3 Ka = Color3();   // Ambient
    Color3 Kd = Color3(1,1,1); // Diffuse
    Color3 Ks = Color3();   // Specular
    Color3 Tf = Color3();   // Transmission filter

    float Ns = 0.0f;  // Specular exponent [0,1000]
    float d = 1.0f;   // Transparency/dissolve [0,1]
    float Ni = 1.0f;  // Refractive index [0.001, 10]
    int illum = 2;    // Illumination model [0–10]

    bool isTransparent() const {
        return d < 1.0f || illum >= 4;
    }

    bool isValid() const {
        return Ka.isValid() && Kd.isValid() && Ks.isValid() && Tf.isValid()
            && Ns >= 0.0f && Ns <= 1000.0f
            && d >= 0.0f && d <= 1.0f
            && Ni >= 0.001f && Ni <= 10.0f
            && illum >= 0 && illum <= 10;
    }
};

#endif
