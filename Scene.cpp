#include "BVH.hpp"
#include <vector>

class Scene{
    std::vector<Triangle> triangles;
    BVH* root = nullptr;

    Scene(){
       root = BVH().buildBVH(triangles);
    }
};