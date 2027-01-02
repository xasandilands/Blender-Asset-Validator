#include "Validator.h"
#include <cmath>
#include <string>

namespace
        {
            //method for checking scale
            void checkMeshScale(const MeshData& mesh, std::vector<ValidationIssue>& issues)
            {
                //tolerence for floating-point drift on exported values
                constexpr float epsilon = 1e-4f;

                //checks if axes are > 0
                if(mesh.scale.x <= 0.0f ||
                    mesh.scale.y <= 0.0f ||
                    mesh.scale.z <= 0.0f)
                {
                    issues.push_back({Severity::Error, mesh.name, "Mesh has 0 or negative scale"});
                    return;
                }
                //checks if axes are (1, 1, 1)
                if(std::fabs(mesh.scale.x - 1.0f) > epsilon ||
                    std::fabs(mesh.scale.y - 1.0f) > epsilon ||
                    std::fabs(mesh.scale.z - 1.0f) > epsilon)
                {
                    issues.push_back({Severity::Warning, mesh.name, "Mesh scale is not applied (expected is 1, 1, 1)"});
                }
            
            }
        }

std::vector<ValidationIssue> Validator::validate(const SceneData& scene, const ValidationConfig& config) const
{
    std::vector<ValidationIssue> issues;
    
    //looping through scene meshes
    for(const MeshData& mesh : scene.meshes)
    {
        //checks if vertex count and face count are within maximums
        if(mesh.vertexCount > config.maxVertices)
        {
            issues.push_back({Severity::Error, mesh.name, "Vertex count exceeds maximum. Vertex count: " 
                + std::to_string(mesh.vertexCount) + ". Maximum: " + std::to_string(config.maxVertices)});
        }
        if(mesh.faceCount > config.maxFaces)
        {
             issues.push_back({Severity::Error, mesh.name, "Face count exceeds maximum. Face count: " 
                + std::to_string(mesh.faceCount) + ". Maximum: " + std::to_string(config.maxFaces)});
        }

        //checks if UVs and normals exist
        if(mesh.uvCount == 0)
        {
            issues.push_back({Severity::Error, mesh.name, "No UVs found"});
        }
        if(mesh.normalCount == 0)
        {
            issues.push_back({Severity::Error, mesh.name, "No normals found"});
        }
        //checks if faces are triangulated
        if(config.checkTriangulated && mesh.nonTriangular)
        {
            issues.push_back({Severity::Warning, mesh.name, "Non-triangulated faces"});
        }
        
        if(config.checkScale)
        {
            checkMeshScale(mesh, issues);
        }
    }

    //checks if bone count is within maximum
    if(config.checkCharacter && scene.boneCount > config.maxBones)
    {
        issues.push_back({Severity::Error, "Scene", "Bone count exceeds maximum. Bone count: " 
            + std::to_string(scene.boneCount) + ". Maximum: " + std::to_string(config.maxBones)});
    }

    return issues;
}