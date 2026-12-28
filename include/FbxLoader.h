#pragma once

#include "SceneData.h"
#include "IAssetLoader.h"
#include <string>

class FbxLoader : public IAssetLoader
{
    public:
        SceneData load(const std::string& filePath) override;
};