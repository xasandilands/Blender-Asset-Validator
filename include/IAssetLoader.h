#pragma once

#include <string>
#include "SceneData.h"

//loads obj/fbx file from scene data
class IAssetLoader
{
    public:
        virtual ~IAssetLoader() = default;
        virtual SceneData load (const std::string& filepath) = 0;
};