#ifndef TEXTURE_HPP
#define TEXTURE_HPP

#include <string>
#include <vector>
#include <iostream>
#include "Color.hpp"
#include "../generation/stb_image.hpp"

class Texture {
public:
    int width = 0;
    int height = 0;
    int channels = 0;
    std::vector<unsigned char> pixels;

    Texture() = default;

    Texture(const std::string& filepath) {
        unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &channels, 0);
        if (data) {
            pixels.assign(data, data + width * height * channels);
            stbi_image_free(data);
        } else {
            std::cerr << "[Texture] Error: Failed to load texture: " << filepath << std::endl;
        }
    }

    Color3f getColor(float u, float v) const {
        if (pixels.empty()) {
            return Color3f(1.0f, 0.0f, 1.0f); // Return magenta for missing texture
        }

        // Clamp UV coordinates and flip V for standard OBJ format
        u = std::max(0.0f, std::min(1.0f, u));
        v = 1.0f - std::max(0.0f, std::min(1.0f, v));

        int x = static_cast<int>(u * (width - 1));
        int y = static_cast<int>(v * (height - 1));
        int index = (y * width + x) * channels;

        if (index + channels > pixels.size()) {
             return Color3f(1.0f, 0.0f, 1.0f); // Out of bounds
        }

        float r = pixels[index] / 255.0f;
        float g = (channels > 1) ? pixels[index + 1] / 255.0f : r;
        float b = (channels > 2) ? pixels[index + 2] / 255.0f : r;

        return Color3f(r, g, b);
    }

    bool isValid() const {
        return !pixels.empty();
    }
};

#endif