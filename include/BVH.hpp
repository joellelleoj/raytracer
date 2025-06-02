#include "AABB.hpp"
#include "Triangle.hpp"
#include <vector>

#define MAX_TRIANGLES 2

struct BVH{
    AABB box;
    BVH* left;
    BVH* right;
    std::vector<Triangle> triangles;

    BVH() : box(AABB()), left(nullptr), right(nullptr) {}
    BVH(std::vector<Triangle> tri) : box(AABB()), left(nullptr), right(nullptr), triangles(tri) {}
    BVH(AABB b) :box(b), left(nullptr), right(nullptr) {}
    BVH(AABB b, std::vector<Triangle> tri) : box(b), left(nullptr), right(nullptr), triangles(tri) {}


    BVH* buildBVH(std::vector<Triangle>& t){
        AABB nodeBox;
        for (auto& tri : t) {
            nodeBox.expand(tri.v0);
            nodeBox.expand(tri.v1);
            nodeBox.expand(tri.v2);
        }

        if(t.size() <= MAX_TRIANGLES){
            return new BVH(nodeBox, t);
        }

        std::vector<Triangle> left, right;
        float splitPos = nodeBox.centerX();

        for (auto& tri : t) {
            float centerX = tri.centerX();
            if (centerX < splitPos) {
                left.push_back(tri);
            } else {
                right.push_back(tri);
            }
        }

        AABB leftBox;
        for(auto& tri : left){
            leftBox.expand(tri.v0);
            leftBox.expand(tri.v1);
            leftBox.expand(tri.v2);
        }

        AABB rightBox;
        for(auto& tri : right){
            rightBox.expand(tri.v0);
            rightBox.expand(tri.v1);
            rightBox.expand(tri.v2);
        }

        if (left.empty() || right.empty()) {
            size_t mid = t.size() / 2;
            left.assign(t.begin(), t.begin() + mid);
            right.assign(t.begin() + mid, t.end());
        }

        BVH* node = new BVH();
        node->box = nodeBox;
        node->left = buildBVH(left);
        node->right = buildBVH(right);
        return node;
    }

};