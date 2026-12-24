#include "ObjLoader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

SceneData ObjLoader::load(const std::string& filePath)
{
    std::ifstream file(filePath);
    if(!file.is_open())
    {
        throw std::runtime_error("Failed to open the obj file at path: " + filePath);
    }

    SceneData scene;
    scene.sourcePath = filePath;
    MeshData currMesh;
    std::string line;

    while(std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string prefix;
        if(!(iss >> prefix))
        {
            //skips empty/white-space lines in file
            continue;
        }

        if(prefix == "o" || prefix == "g")
        {
            if(currMesh.vertexCount > 0 || currMesh.faceCount > 0)
            {
                if(currMesh.name.empty())
                {
                    currMesh.name = "DefaultMesh";
                }
                scene.meshes.push_back(currMesh);
                currMesh = MeshData{};
            }
            iss >> currMesh.name;
        }
        else if(prefix == "v")
        {
            currMesh.vertexCount++;
        }
        else if(prefix == "vt")
        {
            currMesh.uvCount++;
        }
        else if(prefix == "vn")
        {
            currMesh.normalCount++;
        }
        else if(prefix == "f")
        {
            currMesh.faceCount++;

            std::string token;
            std::size_t vertsInFace = 0;
            
            while(iss >> token)
            {
                vertsInFace++;
            }

            if(vertsInFace != 3)
            {
                currMesh.nonTriangular = true;
            }
        }
    }

    if(currMesh.vertexCount > 0 || currMesh.faceCount > 0)
    {
        if(currMesh.name.empty())
        {
            currMesh.name = "DefaultMesh";
        }
        scene.meshes.push_back(currMesh);
    }

    return scene;
}