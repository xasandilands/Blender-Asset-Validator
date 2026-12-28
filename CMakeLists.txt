cmake_minimum_required(VERSION 3.16)
project(AssetValidator LANGUAGES C CXX)

# std::filesystem needs C++17 or newer
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(validator
    src/main.cpp
    src/ObjLoader.cpp
    src/FbxLoader.cpp
    src/Validator.cpp
    external/ufbx.c
)

target_include_directories(validator PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/external
)