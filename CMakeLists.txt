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

set(RAYTRACER_SOURCES
    main.cpp
    geometry/Object.cpp
    generation/Camera.cpp
    generation/Generation.cpp
    generation/stb_image_impl.cpp
    generation/stb_image_write_impl.cpp
    parser/MaterialLoader.cpp
    parser/OBJLoader.cpp
)

add_executable(raytracer ${RAYTRACER_SOURCES})

if(WIN32)
    target_compile_definitions(raytracer PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()