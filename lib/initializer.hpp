#pragma once

#include "src/helper.hpp"
#include "lib/Config.hpp"

#define RENDERER_OK 0

class PSInit{
protected:
    static int Initialization(){
        PSLOG::start  ("Starting the Renderer", true, false);
        PSLOG::ok     ("test",                  false, false);
        PSLOG::info   ("test",                  false, false);
        PSLOG::error  ("test",                  false, false);
        PSLOG::test   ("test",                  false, false);
        PSLOG::warning("test",                  false, true);

        std::filesystem::path tempPath = "RendererInitializationTestTemporaryFiles";
        std::error_code ec; // directory
        std::error_code ec1;// remove
        std::filesystem::create_directories(tempPath, ec);
        if(ec){
            msgBoxA("Cannot Create Directories");
            return -100;
        }

        std::ofstream tempFile(tempPath / "tasedTaskByTempurary.txt");
        if(!tempFile){
            msgBoxA("Cannot Create File\n No Permission");
            return -101;
        }
        tempFile << "TEXT";
        tempFile.close();
    
        std::filesystem::remove_all(tempPath, ec1);
        if(ec1){
            msgBoxA("Cannot Remove Created Files");
            return -102;
        }

        if(!PS::CONFIG::LoadOrCreate()){
            msgBoxA("Cannot Load Renderer Configuration");
            return -103;
        }

        return 0;
    }
};