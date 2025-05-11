#ifndef SCENE_HPP
#define SCENE_HPP

#include "Object.hpp"
#include <memory>
#include <vector>

class Scene {
private:
    std::vector<std::unique_ptr<Object>> objects;
public:
    void addObject(std::unique_ptr<Object> obj) {
        objects.push_back(std::move(obj));
    }

    const std::vector<std::unique_ptr<Object>>& getObjects() const {
        return objects;
    }
};

#endif
