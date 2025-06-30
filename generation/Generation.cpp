#include "Generation.hpp"
#include <cmath>

#define MAX_RECURSION_DEPTH 5
#define SHADOW_EPSILON 1e-4

std::optional<Vector3> refract(const Vector3& incident, const Vector3& normal, double eta_ratio) {
    double cos_theta_i = -incident.dot(normal);
    double sin2_theta_t = eta_ratio * eta_ratio * (1.0 - cos_theta_i * cos_theta_i);

    // Totalreflexion
    if (sin2_theta_t > 1.0) {
        return std::nullopt;
    }

    double cos_theta_t = std::sqrt(1.0 - sin2_theta_t);
    return (incident * eta_ratio) + (normal * (eta_ratio * cos_theta_i - cos_theta_t));
}

double schlick(double cosine, double ref_idx_ratio) {
    double r0 = (1.0 - ref_idx_ratio) / (1.0 + ref_idx_ratio);
    r0 = r0 * r0;
    return r0 + (1.0 - r0) * std::pow((1.0 - cosine), 5);
}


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
        
        Ray shadowRay(hit.position + surfaceNormalVec * SHADOW_EPSILON, lightDir);
        HitInfo shadowHit;
        if (scene->intersect(shadowRay, shadowHit) && shadowHit.distance < lightDistance) {
            continue;
        }

        float attenuation = light.intensity / (lightDistance * lightDistance);

        double diffuseFactor = std::max(0.0, surfaceNormalVec.dot(lightDir));
        directColor.r += diffuseColor.r * diffuseFactor * attenuation;
        directColor.g += diffuseColor.g * diffuseFactor * attenuation;
        directColor.b += diffuseColor.b * diffuseFactor * attenuation;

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
        hit.ray = &ray;
        hit.material = hit.object->getMaterialForTriangle(hit.originalTriangleIndex);
        
        if (!hit.material) {
            return Color3f(1, 0, 1);
        }

        const Material& mat = *hit.material;
        Color3f emittedColor = mat.Ke;

        if (mat.isTransparent()) {
            Color3f finalColor;
            Vector3 incident = ray.direction.normalized();
            Vector3 normal = hit.normal.asVector();
            double cosine = incident.dot(normal);

            double eta_i = 1.0;
            double eta_t = mat.Ni;
            
            if (cosine > 0) {
                std::swap(eta_i, eta_t);
                normal = normal.flip();
            } else {
                cosine = -cosine;
            }

            double eta_ratio = eta_i / eta_t;
            
            double reflectance = schlick(cosine, eta_ratio);
            Color3f reflectionColor(0,0,0);

            Color3f refractionColor(0,0,0);
            auto refracted_dir_opt = refract(incident, normal, eta_ratio);

            if (!refracted_dir_opt.has_value()) {
                reflectance = 1.0;
            } else {
                Ray refractionRay(hit.position - normal * SHADOW_EPSILON, refracted_dir_opt.value().normalized());
                refractionColor = trace(refractionRay, scene, depth - 1);
            }

            Vector3 reflectDir = (incident + normal * (2.0 * cosine)).normalized();
            Ray reflectionRay(hit.position + normal * SHADOW_EPSILON, reflectDir);
            reflectionColor = trace(reflectionRay, scene, depth - 1);

            finalColor.r = reflectionColor.r * reflectance + refractionColor.r * (1.0f - reflectance);
            finalColor.g = reflectionColor.g * reflectance + refractionColor.g * (1.0f - reflectance);
            finalColor.b = reflectionColor.b * reflectance + refractionColor.b * (1.0f - reflectance);
            return finalColor;
        }

        Color3f directShading = calculateDirectShading(hit, scene);
        Color3f finalColor = emittedColor + directShading;

        bool isReflective = mat.Ks.r > 0.0f || mat.Ks.g > 0.0f || mat.Ks.b > 0.0f;
        if (isReflective) {
            Vector3 viewVec = (ray.origin - hit.position).normalized();
            Vector3 reflectDir = (hit.normal.asVector() * (2.0 * hit.normal.asVector().dot(viewVec))) - viewVec;
            Ray reflectionRay(hit.position + hit.normal.asVector() * SHADOW_EPSILON, reflectDir.normalized());
            
            Color3f reflectionColor = trace(reflectionRay, scene, depth - 1);
            finalColor.r += reflectionColor.r * mat.Ks.r;
            finalColor.g += reflectionColor.g * mat.Ks.g;
            finalColor.b += reflectionColor.b * mat.Ks.b;
        }

        return finalColor;

    } else {
        return Color3f(0.7f, 0.8f, 1.0f);
    }
}

// rendern des Bildes
void render(Camera* cam, Scene* scene){
    int height = cam->height_pixels;
    int width = cam->width_pixels;

    std::vector<unsigned char> raw;
    raw.reserve(height * width * 3);
    
    for(int y = height - 1; y >= 0; --y){
        if (y % 50 == 0) {
            std::cout << "\rScanlines remaining: " << y << ' ' << std::flush;
        }
        for(int x = 0; x < width; ++x){
            double u = (double)x / (width - 1);
            double v = (double)y / (height - 1);
            
            Ray ray = cam->get_ray(u, v);
            Color3f pixelColor = trace(ray, scene, MAX_RECURSION_DEPTH);
            Color3u8 finalPixelColor = pixelColor.to_u8();
            raw.push_back(finalPixelColor.r);
            raw.push_back(finalPixelColor.g);
            raw.push_back(finalPixelColor.b);
        }
    }
    std::cout << "\nRender complete." << std::endl;
    save_image_as_png(raw, width, height);
}

//Speichern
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
