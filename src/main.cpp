#include "IAssetLoader.h"
#include "ObjLoader.h"
#include "FbxLoader.h"
#include "Validator.h"

#include <filesystem>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

//export fuction for .blend
bool runBlenderExport(const std::string& blendPath,
                      const std::string& outPath,
                      const std::string& scriptPath)
{
    std::string cmd = "blender --background \"" + blendPath + "\" --python-exit-code 1 --python \"" 
    + scriptPath + "\" -- \"" + outPath + "\"";

    int exitCode = std::system(cmd.c_str());
    return exitCode == 0;
}

int main(int argc, char* argv[])
{
    //arg count must be > 2
    if(argc < 2)
    {
        std::cerr << "Usage: Validator <file_path> [--character] [--obj]\n ";
        return 1;
    }

    std::string inputPath = argv[1];
    ValidationConfig config;
    std::string exportFormat = ".fbx"; // default for .blend files

    //check args for character or .obj
    for(int i = 2; i < argc; ++i)
    {
        std::string arg = argv[i];

        if(arg == "--character")
        {
            config.checkCharacter = true;
        }
        else if(arg == "--obj")
        {
            exportFormat = ".obj";
        }
        else
        {
            std::cerr<<"Unknown flag: " << arg << "\n";
            return 1;
        }
    }

    //extracting extension
    std::filesystem::path path(inputPath);
    std::string ext = path.extension().string();

    std::unique_ptr<IAssetLoader> loader;
    
    //export .blend
    if(ext == ".blend")
    {
        std::filesystem::path outPath = path;
        outPath.replace_extension(exportFormat);

        //check which script to use
        std::string scriptPath = (exportFormat == ".obj")
        ? "scripts/export_obj.py"
        : "scripts/export_fbx.py";

        std::cout << "Exporting " << inputPath << " -> " << outPath.string() << "...\n";

        if(!runBlenderExport(inputPath, outPath.string(), scriptPath))
        {
            std::cerr << "Blender export failed\n";
            return 1;
        }

        inputPath = outPath.string();
        path = outPath;
        ext = exportFormat;
    }

    //if not a .blend, check if .obj or .fbx and use appropriate loader
    if(ext == ".obj")
    {
        loader = std::make_unique<ObjLoader>();
    }
    else if(ext == ".fbx")
    {
        loader = std::make_unique<FbxLoader>();
    }
    else
    {
        std::cerr<<"Extension is not a .obj, .fbx or a .blend\n";
        return 1;
    }

    //check for validation issues
    try
    {
        SceneData scene = loader->load(inputPath);
        Validator validator;
        std::vector<ValidationIssue> issues = validator.validate(scene, config);

        if(issues.empty())
        {
            std::cout << "PASS: " << inputPath << " has no issues\n";
        }

        bool hasErrors = false;
        
        for(const ValidationIssue& issue : issues)
        {
            std::string label;
            if(issue.serverity == Severity::Error)
            {
                label = "[ERROR]";
                hasErrors = true;
            }
            else if (issue.serverity == Severity::Warning)
            {
                label = "[WARNING]";
            }
            else
            {
                label= "[INFO]";
            }

            std::cout << label << " [" << issue.meshName << "] " <<issue.message << "\n";
        }
        return hasErrors ? 1 : 0;
    }
    catch(const std::exception& e)
    {
        std::cerr<< e.what() << "\n";
        return 1;
    }
}


