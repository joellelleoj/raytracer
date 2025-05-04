cmake_minimum_required(VERSION 3.10)
project(MeshViewer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Include header files
include_directories(include)

# Add your source files here
add_executable(mesh_viewer
    main.cpp
)

# For Windows secure CRT warnings
if(WIN32)
    target_compile_definitions(mesh_viewer PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
