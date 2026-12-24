#pragma once

#include <string>
#include "SceneData.h"
#include "IAssetLoader.h"

class ObjLoader : public IAssetLoader
{
    public:
        SceneData load(const std::string& filePath) override;
};