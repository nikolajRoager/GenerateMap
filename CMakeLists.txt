cmake_minimum_required(VERSION 4.0)
project(GenerateFinalMap)

set(CMAKE_CXX_STANDARD 20)


find_package(PNG REQUIRED)
link_libraries(png)

add_executable(GenerateFinalMap main.cpp
        loadGrayscalePng.h
        loadGrayscalePng.cpp
        noiseGenerator.cpp)
