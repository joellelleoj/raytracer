cmake_minimum_required(VERSION 3.10)
project(RayTracer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(
    ${CMAKE_SOURCE_DIR}/geometry
    ${CMAKE_SOURCE_DIR}/math
    ${CMAKE_SOURCE_DIR}/material
    ${CMAKE_SOURCE_DIR}/parser
    ${CMAKE_SOURCE_DIR}/generation
)


# Gather source files
file(GLOB_RECURSE SOURCES
    "material/*.cpp"
    "geometry/*.cpp"
    "math/*.cpp"
    "parser/*.cpp"
    "main.cpp"
    "generation/*.cpp"
)

# Exclude includes from compile list if needed
list(FILTER SOURCES EXCLUDE REGEX ".*include/.*")

# 🔧 Compile all .cpp files
add_executable(raytracer ${SOURCES})

# For Windows secure CRT warnings
if(WIN32)
    target_compile_definitions(raytracer PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

# main2.cpp als Testprogramm bauen
add_executable(main2
    main2.cpp
    geometry/Object.cpp
    parser/OBJLoader.cpp
    parser/MaterialLoader.cpp
    generation/Camera.cpp
    generation/Generation.cpp
    generation/stb_image_write_impl.cpp  
    # ggf. weitere .cpp-Dateien, die für den Test gebraucht werden
    # z.B. math/BVH.cpp, math/AABB.cpp, math/Vector3.cpp, etc.
)

target_link_libraries(main2 PRIVATE) # Falls du Libraries brauchst, hier eintragen
