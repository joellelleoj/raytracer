#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.hpp"
#include <iostream>
#include <vector>
#include <filesystem>
#include <string>
#include "RGB.hpp"
#include "Timer.hpp"

// Höhe und Breite (Anzahl der gesamten Pixel des krierten Bildes)
const int width = 256; 
const int height = 256;

static int imageCounter = 0;
static std::vector<RGB> colors (height * width, RGB::black());
std::vector<unsigned char> to_raw_image_data(const std::vector<RGB>& colors);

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

int main() {
    // Farben (Rot, Grün und Blau) werden in Werten von 0 bis 255 abgespeichert
    Timer t;
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            colors.at(i * width + j).r = static_cast<unsigned char>((double(i) / (width - 1)) * 255);
            colors.at(i * width + j).g = static_cast<unsigned char>((double(j) / (height - 1)) * 255);
            int answer = i;
            answer /= j;
            std::cout << "I: " << i << ", J: " << j << " i/= j " << answer << std::endl; 
        }
    }
    std::vector<unsigned char> image_data = to_raw_image_data(colors);
    save_image_as_png(image_data, width, height);


}

std::vector<unsigned char> to_raw_image_data(const std::vector<RGB>& colors) {
    std::vector<unsigned char> raw;
    raw.reserve(colors.size() * 3);

    for (const auto& c : colors) {
        raw.push_back(c.r);
        raw.push_back(c.g);
        raw.push_back(c.b);
    }

    return raw;
}

