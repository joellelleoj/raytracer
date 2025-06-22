#include "Generation.hpp"

//Strahlverfolgung
HitInfo raytrace(const Ray& ray, Scene* scene) {
    HitInfo hitinfo;
    scene->intersect(ray, hitinfo); // Das nutzt das globale BVH!
    return hitinfo;
}

//Speichern
void save_image_as_png(const std::vector<unsigned char>& image_data, int width, int height) {
    // Speichern als PNG-Datei
    std::string filename_string;
    if(imageCounter == 0){
        filename_string = "generatedImages/output.png";
    } else {
        filename_string = "generatedImages/output" + std::to_string(imageCounter) + ".png";
    }
    const char* filename = filename_string.c_str();
    if(!(std::filesystem::exists("generatedImages") && std::filesystem::is_directory("generatedImages"))){
        try{
            std::filesystem::create_directory("generatedImages");
            std::cout << "Verzeichnes \"generatedImages\" erstellt!" << std::endl;
        } catch (const std::filesystem::filesystem_error& e){
            std::cerr << "Fehler beim Erstellen des Verzeichnisses: " << e.what() << std::endl;
        }
    }
    stbi_write_png(filename, width, height, 3, image_data.data(), width * 3);
    imageCounter++;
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
            Color3u8 color;
            HitInfo hit = raytrace(ray, scene);
            if(hit.distance < std::numeric_limits<double>::max()){
                hitCount++;
                if (hit.material) {
                    color = hit.material->Kd.to_u8(); // Nur Materialfarbe
                } else {
                    color = Color3f(1,0,1).to_u8(); // fallback: magenta für fehlendes Material
                }
            } else{
                color = Color3f(1,1,1).to_u8(); // Hintergrund
            }
            raw.push_back(color.r);
            raw.push_back(color.g);
            raw.push_back(color.b);
        }
    }
    std::cout << "Pixel mit Hit: " << hitCount << std::endl;
    save_image_as_png(raw, width, height);
}


