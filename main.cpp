#include "parser/DebugOBJ.hpp"

int main() {
    try {
        std::string path = "../test.obj";
        debugOBJLoader(path);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }
}