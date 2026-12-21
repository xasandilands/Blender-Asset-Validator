#pragma once //prevents header from being in twice

#include <string>
#include <vector>
#include <cstddef>

struct Vec3{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct MeshData{
    std::string name;
    std::size_t vertexCount = 0;
    std::size_t uvCount = 0;
    std::size_t normalCount = 0;
    std::size_t faceCount = 0;
    bool nonTriangular = false;
    Vec3 scale = {1.0f, 1.0f, 1.0f};
};

struct SceneData{
    std::vector<MeshData> meshes;
    std::size_t boneCount = 0;
    std::string sourcePath;
};