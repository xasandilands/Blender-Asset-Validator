#pragma once

#include "SceneData.h"
#include <string>
#include <cstddef>
#include <vector>

//enum instead of passing raw strings, keeps names scoped so wont clash w/ anything else
//in project
enum class Severity
{
    Info, 
    Warning, 
    Error
};

//each problem found becomes a validation issue
struct ValidationIssue
{
    Severity severity;
    std::string meshName;
    std::string message;
};

//grouped thresholds configs into struct
struct ValidationConfig
{
    std::size_t maxVertices = 10000;
    std::size_t maxFaces = 10000;
    std::size_t maxBones = 1000;
    bool checkCharacter = false;
    bool checkTriangulated = true;
    bool checkScale = true;
};

//one method takes scene path and validation config
class Validator
{
    public:
        std::vector<ValidationIssue> validate(const SceneData& scene, const ValidationConfig& config) const;
};