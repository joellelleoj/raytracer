#ifndef HITINFO_HPP
#define HITINFO_HPP

#include "Point3.hpp"
#include "Normal.hpp"
#include "../material/Material.hpp"

struct Object;

/**
 * @brief Speichert Informationen über einen Schnittpunkt eines Strahls mit einem Objekt.
 */
struct HitInfo {
    Point3 position;             // exakter Schnittpunkt im Raum
    Normal normal;               // Oberflächennormale am Trefferpunkt
    double distance = std::numeric_limits<double>::max();  // Abstand vom Ray-Ursprung
    const Object* object = nullptr; // Zeiger auf das getroffene Objekt
    bool hit = false;            // true, wenn ein Treffer stattgefunden hat
    const Material* material = nullptr;


    HitInfo() = default;
    
    // Liefert true, wenn gültiger Treffer 
    // need to implement proper calculations
    bool isValid() const {
        return hit && distance < std::numeric_limits<double>::max();
    }
};

#endif