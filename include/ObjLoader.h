#pragma once

#include "SceneData.h"
#include "IAssetLoader.h"
#include <string>

class ObjLoader : public IAssetLoader
{
    public:
        SceneData load(const std::string& filePath) override;
};