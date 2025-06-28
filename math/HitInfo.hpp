#ifndef HITINFO_HPP
#define HITINFO_HPP

#include "Point3.hpp"
#include "Normal.hpp"
#include "../material/Material.hpp"
#include "Vector2.hpp"
#include "Ray.hpp"

struct Ray; 
struct Object;

/**
 * @brief Speichert Informationen über einen Schnittpunkt eines Strahls mit einem Objekt.
 */
struct HitInfo {
    Point3 position;             // exakter Schnittpunkt im Raum
    Normal normal;               // Oberflächennormale am Trefferpunkt
    Vector2 uv;
    double distance = std::numeric_limits<double>::max();  // Abstand vom Ray-Ursprung
    const Object* object = nullptr; // Zeiger auf das getroffene Objekt
    bool hit = false;            // true, wenn ein Treffer stattgefunden hat
    const Material* material = nullptr;
    size_t originalTriangleIndex = std::numeric_limits<size_t>::max(); // Index of the hit triangle within its original object
    const Ray* ray = nullptr; 
    HitInfo() = default;
    
    // Liefert true, wenn gültiger Treffer 
    // need to implement proper calculations
    bool isValid() const {
        return hit && distance < std::numeric_limits<double>::max();
    }
};

#endif