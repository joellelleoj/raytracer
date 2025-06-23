#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include "Color.hpp"
#include <string>

/**
 * @brief Represents material parameters from an MTL file.
 */
struct Material {
    std::string name;

    // Material color components
    Color3f Ka = Color3f(0.0f, 0.0f, 0.0f); // Ambient color
    Color3f Kd = Color3f(1.0f, 1.0f, 1.0f); // Diffuse color
    Color3f Ks = Color3f(0.0f, 0.0f, 0.0f); // Specular color
    Color3f Tf = Color3f(0.0f, 0.0f, 0.0f); // Transmission filter color (transparency filter)
    Color3f Ke = Color3f(0.0f, 0.0f, 0.0f); // Emissive color

    // Material scalar properties
    float Ns = 0.0f;  // Specular exponent (shininess) [0, 1000]
    float d = 1.0f;   // Dissolve (transparency) [0, 1]. 1.0 is fully opaque.
    float Ni = 1.0f;  // Index of Refraction [0.001, 10]
    int illum = 2;    // Illumination model [0–10]

    // Texture map paths
    std::string map_Ka_path; // Ambient texture map
    std::string map_Kd_path; // Diffuse texture map (most common)
    std::string map_Ks_path; // Specular texture map
    std::string map_Ns_path; // Specular exponent texture map
    std::string map_d_path;  // Dissolve (alpha) texture map
    std::string map_bump_path; // Bump map / Normal map
    std::string map_disp_path; // Displacement map


    bool isTransparent() const {
        return d < 1.0f;
    }

    bool isValid() const {
        return Ns >= 0.0f && Ns <= 1000.0f
            && d >= 0.0f && d <= 1.0f
            && Ni >= 0.001f && Ni <= 10.0f
            && illum >= 0 && illum <= 10;
    }
};

#endif