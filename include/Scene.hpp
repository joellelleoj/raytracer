#ifndef SCENE_H
#define SCENE_H
#include <vector>
#include <memory>
#include "Object.hpp"

/**
 * @brief Szene mit Liste von Objekten.
 */
class Scene{
    public:
        std::vector<std::unique_ptr<Object>> objects; 
        // std::vector<Light> lights;
        // Camera camera;

        // Fügt ein neues Objekt hinzu
        void addObject(std::unique_ptr<Object> obj) {
            objects.push_back(std::move(obj));
        }

        // Zugriff auf Objektliste
        const std::vector<std::unique_ptr<Object>>& getObjects() const {
            return objects;
        }
        
};

#endif 