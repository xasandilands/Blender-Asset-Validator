#include <string>
#include "FbxLoader.h"
#include "ufbx.h"
#include <stdexcept>

SceneData FbxLoader::load(const std::string& filePath)
{
    //load scene, returns raw pointer to a ufbx scene, fills out ufbx_error if error occurs
    ufbx_error error;
    ufbx_scene* fbxScene = ufbx_load_file(filePath.c_str(), nullptr, &error);
    if(!fbxScene)
    {
        throw std::runtime_error(std::string("Failed to load FBX file: ") + error.description.data);
    }

    SceneData scene;
    scene.sourcePath = filePath;

    //looping thought file nodes
    for(std::size_t i = 0; i < fbxScene->nodes.count; i++)
    {
        //set current node to data at i
        ufbx_node* node = fbxScene->nodes.data[i];
        
        //check if current node is a bone
        if(node->bone != nullptr)
        {
            scene.boneCount++;
        }

        //skip other nodes that arent meshes
        if(node->mesh == nullptr)
        {
            continue;
        }

        //assign variables to mesh, give mesh default name if no name is given
        MeshData mesh;
       
        mesh.name = (node->name.data && node->name.length > 0) ? node->name.data : "UnnamedMesh";
        mesh.vertexCount = node->mesh->num_vertices;
        mesh.uvCount = node->mesh->vertex_uv.exists ? node->mesh->vertex_uv.values.count : 0;
        mesh.normalCount = node->mesh->vertex_normal.exists ? node->mesh->vertex_normal.values.count : 0;
        mesh.faceCount = node->mesh->num_faces;
        mesh.nonTriangular = node->mesh->num_triangles != node->mesh->num_faces;
        //convert double scale values to floats
        mesh.scale.x = static_cast<float>(node->local_transform.scale.x);
        mesh.scale.y = static_cast<float>(node->local_transform.scale.y);
        mesh.scale.z = static_cast<float>(node->local_transform.scale.z);

        //push completed mesh with assigned variables
        scene.meshes.push_back(mesh);
    }
    //free fbx scene before returning 
    ufbx_free_scene(fbxScene);
    return scene;
}