#include "../math/HitInfo.hpp"
#include "../math/Ray.hpp"
#include "../geometry/Scene.hpp"
#include "Camera.hpp"
#include "../geometry/Scene.hpp"
#include "../material/Color.hpp"
#include "stb_image_write.hpp"
#include <iostream>
#include <vector>
#include <filesystem>
#include <string>
#include <list>

static int imageCounter;

HitInfo raytrace(const Ray& ray, Scene* scene);

void save_image_as_png(const std::vector<unsigned char>& image_data, int width, int height);

void render(Camera* cam, Scene* scene);


