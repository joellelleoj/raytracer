# Raytracer (C++)
## Build & Run
```bash
cmake -S . -B build
cmake --build build
cd .\build\Debug\       
.\raytracer.exe         oder .\build\raytracer.exe
```

Im `models/` Ordner gibt es mehrere Beispielmodelle. Diese .obj Dateien können in der `main.cpp` im `OBJLoader::load(".obj", models_dir)` geändert werden.
Gerenderte Bilder werden im Ordner `generatedImages/` geladen. 
