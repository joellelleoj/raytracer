#include "Generation.hpp"

//Strahlverfolgung
HitInfo raytrace(const Ray& ray, Scene* scene){
    HitInfo hitinfo;
    for(auto &object : scene->getObjects()){
        HitInfo hit;
        if(object->intersect(ray, hit) && hit.distance > 1e-8 && hit.distance < hitinfo.distance){
            hitinfo = hit;
        };
    }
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
    for(int y = 0; y < height; y++){
        for(int x = 0; x < width; x++){
            Ray ray = cam->get_ray(x,y);
            Color3 color;
            HitInfo hit = raytrace(ray, scene);
            if(hit.distance < std::numeric_limits<double>::max()){
                color = Color3(1,1,0);      //hit.object->getMaterialForTriangle(); <- da muss farbe für das dreieck hin
            } else{
            color = Color3(1,1,1);          //hier kommt der hintergrund hin
            }
            raw.push_back(color.r*255);
            raw.push_back(color.g*255);
            raw.push_back(color.b*255);
        } 
    }
    save_image_as_png(raw, width, height);
}


