#include "Generation.hpp"
#include <filesystem>
#include <iostream>
#include "stb_image_write.hpp" 

Color3f calculateShadedColor(const Ray& ray, const HitInfo& hit, const Scene* scene) {
    if (!hit.object || hit.originalTriangleIndex == static_cast<size_t>(-1)) {
        return Color3f(1, 0, 1);
    }

    const Material* material = hit.object->getMaterialForTriangle(hit.originalTriangleIndex);
    if (!material) {
        return Color3f(1, 0, 1); // fallback: magenta for missing material
    }

    Color3f finalColor(0, 0, 0); 

    const Material& mat = *material;

    Color3f ambientLight = Color3f(0.1f, 0.1f, 0.1f);
    finalColor.r += mat.Ka.r * ambientLight.r;
    finalColor.g += mat.Ka.g * ambientLight.g;
    finalColor.b += mat.Ka.b * ambientLight.b;

    if (scene->lightSource.isFinite()) {
        Vector3 lightDir = (scene->lightSource - hit.position).normalized();
        Vector3 surfaceNormalVec = hit.normal.asVector();
        double diffuseFactor = std::max(0.0, surfaceNormalVec.dot(lightDir));

        finalColor.r += mat.Kd.r * diffuseFactor;
        finalColor.g += mat.Kd.g * diffuseFactor;
        finalColor.b += mat.Kd.b * diffuseFactor;
    } else {
    }

    if (scene->lightSource.isFinite()) {
        Vector3 viewDir = (ray.origin - hit.position).normalized(); 
        Vector3 lightDir = (scene->lightSource - hit.position).normalized();
        Vector3 surfaceNormalVec = hit.normal.asVector();

        Vector3 reflectionVector = (surfaceNormalVec * (2.0 * surfaceNormalVec.dot(lightDir))) - lightDir;
        reflectionVector = reflectionVector.normalized(); 

        double specularFactor = std::pow(std::max(0.0, reflectionVector.dot(viewDir)), mat.Ns);

        finalColor.r += mat.Ks.r * specularFactor;
        finalColor.g += mat.Ks.g * specularFactor;
        finalColor.b += mat.Ks.b * specularFactor;
    }

    finalColor.r = Color3f::clamp(finalColor.r);
    finalColor.g = Color3f::clamp(finalColor.g);
    finalColor.b = Color3f::clamp(finalColor.b);

    return finalColor;
}


//Strahlverfolgung
HitInfo raytrace(const Ray& ray, Scene* scene) {
    HitInfo hitinfo;
    scene->intersect(ray, hitinfo); // Das nutzt das globale BVH!
    return hitinfo;
}

//Speichern
void save_image_as_png(const std::vector<unsigned char>& image_data, int width, int height) {
    // Sicherstellen, dass das Verzeichnis existiert
    const std::string dir = "generatedImages";
    if (!(std::filesystem::exists(dir) && std::filesystem::is_directory(dir))) {
        try {
            std::filesystem::create_directory(dir);
            std::cout << "Verzeichnis \"generatedImages\" erstellt!" << std::endl;
        } catch (const std::filesystem::filesystem_error& e) {
            std::cerr << "Fehler beim Erstellen des Verzeichnisses: " << e.what() << std::endl;
            return;
        }
    }

    // Eindeutigen Dateinamen finden
    int counter = 0;
    std::string filename_string;
    do {
        if (counter == 0)
            filename_string = dir + "/output.png";
        else
            filename_string = dir + "/output" + std::to_string(counter) + ".png";
        counter++;
    } while (std::filesystem::exists(filename_string));

    const char* filename = filename_string.c_str();
    stbi_write_png(filename, width, height, 3, image_data.data(), width * 3);
    std::cout << "Bild gespeichert als: " << filename << std::endl;
}

// rendern des Bildes
void render(Camera* cam, Scene* scene){
    int height = cam->get_height_pixels();
    int width = cam->get_width_pixels();

    std::vector<unsigned char> raw;
    raw.reserve(height * width * 3);
    int hitCount = 0;
    for(int y = 0; y < height; y++){
        for(int x = 0; x < width; x++){
            Ray ray = cam->get_ray(x,y);
            Color3u8 pixelColor; 
            HitInfo hit = raytrace(ray, scene);
            if(hit.hit){
                hitCount++;
                Color3f shadedColor = calculateShadedColor(ray, hit, scene);
                pixelColor = shadedColor.to_u8();
            } else{
                pixelColor = Color3f(1,1,1).to_u8(); // Hintergrund
            }
            raw.push_back(pixelColor.r);
            raw.push_back(pixelColor.g);
            raw.push_back(pixelColor.b);
        }
    }
    std::cout << "Pixel mit Hit: " << hitCount << std::endl;
    save_image_as_png(raw, width, height);
}