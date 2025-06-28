#include "Generation.hpp"
#include <filesystem>
#include <iostream>
#include "stb_image_write.hpp" 
#include "../math/Ray.hpp" // Now we can include the full Ray definition


#define MAX_RECURSION_DEPTH 5

Color3f calculateDirectShading(const HitInfo& hit, const Scene* scene) {
    Color3f directColor(0.0f, 0.0f, 0.0f);
    const Material& mat = *hit.material;
    
    Color3f diffuseColor = mat.Kd;
    const Texture* diffuseTexture = scene->getTexture(mat.map_Kd_path);
    if (diffuseTexture) {
        diffuseColor = diffuseTexture->getColor(hit.uv.u, hit.uv.v);
    }
    
    Color3f specularColor = mat.Ks;
    const Texture* specularTexture = scene->getTexture(mat.map_Ks_path);
    if (specularTexture) {
        specularColor = specularTexture->getColor(hit.uv.u, hit.uv.v);
    }

    Vector3 surfaceNormalVec = hit.normal.asVector();
    const Texture* normalMap = scene->getTexture(mat.map_bump_path);
    if (normalMap) {
        Color3f normalMapColor = normalMap->getColor(hit.uv.u, hit.uv.v);
        Vector3 tangentSpaceNormal = Vector3(normalMapColor.r * 2.0 - 1.0, normalMapColor.g * 2.0 - 1.0, normalMapColor.b * 2.0 - 1.0).normalized();
        const Vertex& v0 = hit.object->getVertices()[hit.object->getTriangles()[hit.originalTriangleIndex].i0];
        Vector3 T = v0.tangent.normalized();
        Vector3 N = hit.normal.asVector();
        T = (T - N * N.dot(T)).normalized();
        Vector3 B = N.cross(T);
        surfaceNormalVec = (T * tangentSpaceNormal.x + B * tangentSpaceNormal.y + N * tangentSpaceNormal.z).normalized();
    }  

    Color3f ambientLight = Color3f(0.1f, 0.1f, 0.1f);
    directColor.r += diffuseColor.r * ambientLight.r;
    directColor.g += diffuseColor.g * ambientLight.g;
    directColor.b += diffuseColor.b * ambientLight.b;

    for (const auto& light : scene->lights) {
        Vector3 lightDir = (light.position - hit.position);
        double lightDistance = lightDir.length();
        lightDir = lightDir.normalized();
        
        Ray shadowRay(hit.position + surfaceNormalVec * 1e-4, lightDir);
        HitInfo shadowHit;
        if (scene->intersect(shadowRay, shadowHit) && shadowHit.distance < lightDistance) {
            continue;
        }

        float attenuation = light.intensity / (lightDistance * lightDistance);

        double diffuseFactor = std::max(0.0, surfaceNormalVec.dot(lightDir));
        directColor.r += diffuseColor.r * diffuseFactor * attenuation;
        directColor.g += diffuseColor.g * diffuseFactor * attenuation;
        directColor.b += diffuseColor.b * diffuseFactor * attenuation;

        // --- FIX: Use -> to access members of the ray pointer ---
        Vector3 viewDir = (hit.ray->origin - hit.position).normalized(); 
        Vector3 reflectionVector = (surfaceNormalVec * (2.0 * surfaceNormalVec.dot(lightDir))) - lightDir;
        reflectionVector = reflectionVector.normalized(); 
        double specularFactor = std::pow(std::max(0.0, reflectionVector.dot(viewDir)), mat.Ns);
        directColor.r += specularColor.r * specularFactor * attenuation;
        directColor.g += specularColor.g * specularFactor * attenuation;
        directColor.b += specularColor.b * specularFactor * attenuation;
    }
    
    return directColor;
}

Color3f trace(const Ray& ray, const Scene* scene, int depth) {
    if (depth <= 0) {
        return Color3f(0, 0, 0);
    }

    HitInfo hit;
    if (scene->intersect(ray, hit)) {
        // --- FIX: Assign the address of the ray to the pointer ---
        hit.ray = &ray;
        hit.material = hit.object->getMaterialForTriangle(hit.originalTriangleIndex);
        
        if (!hit.material) {
            return Color3f(1, 0, 1);
        }

        Color3f finalColor = calculateDirectShading(hit, scene);
        
        bool isReflective = hit.material->Ks.r > 0.0f || hit.material->Ks.g > 0.0f || hit.material->Ks.b > 0.0f;
        if (isReflective) {
            Vector3 viewVec = (ray.origin - hit.position).normalized();
            Vector3 reflectDir = (hit.normal.asVector() * (2.0 * hit.normal.asVector().dot(viewVec))) - viewVec;
            Ray reflectionRay(hit.position + hit.normal.asVector() * 1e-4, reflectDir.normalized());
            
            Color3f reflectionColor = trace(reflectionRay, scene, depth - 1);
            finalColor.r += reflectionColor.r * hit.material->Ks.r;
            finalColor.g += reflectionColor.g * hit.material->Ks.g;
            finalColor.b += reflectionColor.b * hit.material->Ks.b;
        }

        if (hit.material->isTransparent()) {
            Ray transmittedRay(hit.position - hit.normal.asVector() * 1e-4, ray.direction);
            float transparency = 1.0f - hit.material->d;
            
            Color3f refractionColor = trace(transmittedRay, scene, depth - 1);
            finalColor.r = finalColor.r * (1.0f - transparency) + refractionColor.r * transparency;
            finalColor.g = finalColor.g * (1.0f - transparency) + refractionColor.g * transparency;
            finalColor.b = finalColor.b * (1.0f - transparency) + refractionColor.b * transparency;
        }

        return finalColor;

    } else {
        return Color3f(0.7f, 0.8f, 1.0f);
    }
}

// ... (rest of the file remains the same)

void render(Camera* cam, Scene* scene){
    int height = cam->get_height_pixels();
    int width = cam->get_width_pixels();

    std::vector<unsigned char> raw;
    raw.reserve(height * width * 3);
    
    for(int y = 0; y < height; y++){
        for(int x = 0; x < width; x++){
            Ray ray = cam->get_ray(x,y);
            Color3f pixelColor = trace(ray, scene, MAX_RECURSION_DEPTH);
            Color3u8 finalPixelColor = pixelColor.to_u8();
            raw.push_back(finalPixelColor.r);
            raw.push_back(finalPixelColor.g);
            raw.push_back(finalPixelColor.b);
        }
    }
    save_image_as_png(raw, width, height);
}


void save_image_as_png(const std::vector<unsigned char>& image_data, int width, int height) {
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