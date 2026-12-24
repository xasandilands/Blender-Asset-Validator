#pragma once

#include <string>
#include "SceneData.h"

//Interface for asset loader
class IAssetLoader
{
    public:
        virtual ~IAssetLoader() = default;
        virtual SceneData load (const std::string& filePath) = 0;
};