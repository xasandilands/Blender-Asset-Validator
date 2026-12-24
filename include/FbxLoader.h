#pragma once

#include <string>
#include "SceneData.h"
#include "IAssetLoader.h"

class FbxLoader : public IAssetLoader
{
    public:
        SceneData load(const std::string& filePath) override;
};