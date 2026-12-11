
#pragma once

#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>

#include <PSRenderer_API.h>

namespace PS::CONFIG
{
    const std::string FilePath = "TaskTempurary.psxv";

    inline bool LoadOrCreate()
    {
        namespace fs = std::filesystem;

        // Check if file exists
        if (!fs::exists(FilePath))
        {
            std::ofstream File(FilePath);

            if (!File.is_open())
                return false;

            // Write current framework settings
            File << "WindowName=" << PS::WINDOW::NAME << '\n';
            File << "WindowWidth=" << PS::WINDOW::WIDTH << '\n';
            File << "WindowHeight=" << PS::WINDOW::HEIGHT << '\n';

            File.close();

            return true;
        }

        // Read existing file
        std::ifstream File(FilePath);

        if (!File.is_open()) return false;

        std::string Line;

        while (std::getline(File, Line))
        {
            size_t Separator = Line.find('=');

            if (Separator == std::string::npos) continue;

            std::string Key = Line.substr(0, Separator);
            std::string Value = Line.substr(Separator + 1);

            try
            {
                if (Key == "WindowName") PS::WINDOW::NAME = Value;

                else if (Key == "WindowWidth") PS::WINDOW::WIDTH = std::stoi(Value);

                else if (Key == "WindowHeight") PS::WINDOW::HEIGHT = std::stoi(Value);
            }
            catch (...)
            {
                std::cerr << "PS CONFIG: Invalid value: " << Key << '\n';
            }
        }

        return true;
    }
}
