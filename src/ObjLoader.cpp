#include "ObjLoader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

SceneData ObjLoader::load(const std::string& filePath)
{
    //opening file to read, check if file actually opens
    std::ifstream file(filePath);
    if(!file.is_open())
    {
        throw std::runtime_error("Failed to open the obj file at path: " + filePath);
    }

    //set up of current state before looping though file
    SceneData scene;
    scene.sourcePath = filePath;
    MeshData currMesh;
    std::string line;

    //reading through file
    while(std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string prefix;
        if(!(iss >> prefix))
        {
            //skips empty/white-space lines in file
            continue;
        }

        // "o" or "g" means new object is starting in file
        if(prefix == "o" || prefix == "g")
        {
            //check if current obj mesh has data (vertices or faces)
            if(currMesh.vertexCount > 0 || currMesh.faceCount > 0)
            {
                //if current mesh is unnamed, give default
                if(currMesh.name.empty())
                {
                    currMesh.name = "DefaultMesh";
                }
                //save mesh then reset for next mesh
                scene.meshes.push_back(currMesh);
                currMesh = MeshData{};
            }
            //reads new obj name into currMesh name variable
            iss >> currMesh.name;
        }
        //"v" means new vertex, add to vertexCount
        else if(prefix == "v")
        {
            currMesh.vertexCount++;
        }
        //"vt" means new texture vertex (aka UV), add to uvCount
        else if(prefix == "vt")
        {
            currMesh.uvCount++;
        }
        //"vn" means new normal, add to normalCount
        else if(prefix == "vn")
        {
            currMesh.normalCount++;
        }
        //"f" means new face, add to faceCount and check number of vertices that 
        //follow "f" on the same line (# vertices in face). If != 3, then nonTriangular is true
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

    //read last obj
    if(currMesh.vertexCount > 0 || currMesh.faceCount > 0)
    {
        if(currMesh.name.empty())
        {
            currMesh.name = "DefaultMesh";
        }
        scene.meshes.push_back(currMesh);
    }

    //return the scene variable
    return scene;
}