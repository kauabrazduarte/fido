cmake_minimum_required(VERSION 3.16)
project(fido_face_preview LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)

add_executable(fido-face-preview
    main.cpp
    ../core/components/face/face_renderer.cpp
)
target_include_directories(fido-face-preview PRIVATE ../core/components/face/include)
target_link_libraries(fido-face-preview PRIVATE PkgConfig::SDL2)
