#include "Generation.hpp"
#include <filesystem>
#include <iostream> // Ensure iostream is included for std::cout, std::cerr
#include "stb_image_write.hpp" // For stbi_write_png

// Helper function to perform basic shading
// This function will now be responsible for getting the material and calculating the final color.
Color3f calculateShadedColor(const Ray& ray, const HitInfo& hit, const Scene* scene) { //    // Check if the hit information is complete enough for shading.
    // If hit.object or hit.originalTriangleIndex is invalid, fallback to magenta.
    if (!hit.object || hit.originalTriangleIndex == static_cast<size_t>(-1)) { // static_cast for clarity of -1
        // std::cerr << "[Shading] HitInfo missing object or triangle index. Falling back to magenta.\n";
        return Color3f(1, 0, 1);
    }

    // Retrieve the material using the hit.object and its original triangle index
    const Material* material = hit.object->getMaterialForTriangle(hit.originalTriangleIndex);
    if (!material) {
        // std::cerr << "[Shading] Material not found for hit triangle. Falling back to magenta.\n";
        return Color3f(1, 0, 1); // fallback: magenta for missing material
    }

    Color3f finalColor(0, 0, 0); // Initialize final color to black

    // Get material properties
    const Material& mat = *material; // Use the retrieved material

    // --- Ambient Component ---
    // A small constant ambient light. Adjust this value for overall scene brightness.
    Color3f ambientLight = Color3f(0.1f, 0.1f, 0.1f);
    finalColor.r += mat.Ka.r * ambientLight.r;
    finalColor.g += mat.Ka.g * ambientLight.g;
    finalColor.b += mat.Ka.b * ambientLight.b;

    // --- Diffuse Component ---
    // Make sure your Scene has a lightSource defined and initialized.
    // Assuming scene->lightSource is a Point3 representing light position.
    if (scene->lightSource.isFinite()) { // Check if light source is valid
        Vector3 lightDir = (scene->lightSource - hit.position).normalized();
        
        // Ensure hit.normal is valid and normalized.
        // Normal::asVector() is used to get the Vector3 representation for dot product.
        Vector3 surfaceNormalVec = hit.normal.asVector();

        // Calculate the diffuse intensity using the dot product (N dot L)
        // Clamp to 0 to avoid negative light (light coming from behind the surface)
        double diffuseFactor = std::max(0.0, surfaceNormalVec.dot(lightDir));

        finalColor.r += mat.Kd.r * diffuseFactor;
        finalColor.g += mat.Kd.g * diffuseFactor;
        finalColor.b += mat.Kd.b * diffuseFactor;
    } else {
        // std::cerr << "[Shading] Light source invalid. Skipping diffuse/specular.\n";
    }

    // --- Specular Component (Basic Phong Model) ---
    // Needs camera position for view vector. Assuming cam->eye is available.
    // This requires your 'Camera' class to have a 'get_eye()' method or similar.
    // If not, you might need to pass `cam->eye` to this function or access it via `scene->camera`
    // For simplicity, let's assume Camera* cam is available globally or passed here for now.
    // A better design would pass relevant light/camera data through scene or a lighting struct.

    // For now, let's just make sure it compiles. If `Camera` is not directly accessible here,
    // you might need to adjust how `viewDir` is obtained.
    // For the basic setup, let's try to get it via the ray origin.
    if (scene->lightSource.isFinite()) { // Only calculate if light is valid
        Vector3 viewDir = (ray.origin - hit.position).normalized(); // Ray origin is camera eye
        Vector3 lightDir = (scene->lightSource - hit.position).normalized();
        Vector3 surfaceNormalVec = hit.normal.asVector();

        // Calculate reflection vector R = 2 * (N . L) * N - L
        Vector3 reflectionVector = (surfaceNormalVec * (2.0 * surfaceNormalVec.dot(lightDir))) - lightDir;
        reflectionVector = reflectionVector.normalized(); // Ensure R is normalized

        // Calculate specular intensity (R . V)^Ns
        double specularFactor = std::pow(std::max(0.0, reflectionVector.dot(viewDir)), mat.Ns);

        finalColor.r += mat.Ks.r * specularFactor;
        finalColor.g += mat.Ks.g * specularFactor;
        finalColor.b += mat.Ks.b * specularFactor;
    }


    // Clamp final color components to [0, 1] before returning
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
            Color3u8 pixelColor; // Renamed to avoid confusion and properly assign final color
            HitInfo hit = raytrace(ray, scene);

            if(hit.hit){
                hitCount++;
                // Pass the ray to calculateShadedColor to get the view direction if needed
                Color3f shadedColor = calculateShadedColor(ray, hit, scene); // No need to pass ray.origin explicitly as it's hit.ray.origin or ray.origin
                pixelColor = shadedColor.to_u8();
            } else{
                pixelColor = Color3f(1,1,1).to_u8(); // Background
            }
            raw.push_back(pixelColor.r);
            raw.push_back(pixelColor.g);
            raw.push_back(pixelColor.b);
        }
    }
    std::cout << "Pixel mit Hit: " << hitCount << std::endl;
    save_image_as_png(raw, width, height);
}