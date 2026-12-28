#pragma once

#include "SceneData.h"
#include <string>

//Interface for asset loader
class IAssetLoader
{
    public:
        virtual ~IAssetLoader() = default;
        virtual SceneData load (const std::string& filePath) = 0;
};