#pragma once
#include <GLFW/glfw3.h>
#include <windows.h>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>

const LPCSTR rendName = "RENDERER";

// MAMESPACE
namespace PS {
    struct Color{
        float r = 0.0f; /* Color Red */
        float g = 0.0f; /* Color Green */
        float b = 0.0f; /* Color Blue */
        float a = 1.0f; /* Color Alpha */
    };

    struct State{
        bool Vsync = false; /* Vsync State */
    };
    inline static Color color{};
    inline static State state{};
};

// FUNCTIONS
void msgBoxA(LPCSTR msg, UINT Type = MB_ICONERROR){
    MessageBoxA(NULL, msg, rendName, Type);
}

void FuncDirCreate(std::string path){
    std::error_code path1;
    std::filesystem::create_directories(path, path1);
    if(path1){
        msgBoxA("File System Failed!\n Can't Create any Folder");
        return;
    }
    else std::cout << "Directory Created!" << std::endl;
}

// CLASSES
namespace PS{
    class CLEAN{
    public:
        static int CleanUp(GLFWwindow* window = nullptr, GLFWcursor* cursor = nullptr, bool termination = true){
            if(window) glfwDestroyWindow(window);
            if(cursor) glfwDestroyCursor(cursor);
            if(termination) glfwTerminate();
            return 0;
        }

        static int ErrorCleanUp(LPCSTR ErrorMSG = "ERROR", GLFWwindow* window = nullptr, GLFWcursor* cursor = nullptr, bool termination = true){
            msgBoxA(ErrorMSG);
            if(window) glfwDestroyWindow(window);
            if(cursor) glfwDestroyCursor(cursor);
            if(termination) glfwTerminate();
            return -1;
        }
    };
};

class PSLOG{
public:
    template<typename T>
    static void start(T msg = "START", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[START] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void start(std::ofstream &logfile, T msg = "START", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[START] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[START] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }

    template<typename T>
    static void error(T msg = "ERROR", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[ERROR] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void error(std::ofstream &logfile, T msg = "ERROR", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[ERROR] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[ERROR] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }

    template<typename T>
    static void warning(T msg = "WARNING", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[WARNING] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void warning(std::ofstream &logfile, T msg = "WARNING", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[WARNING] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[WARNING] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }

    template<typename T>
    static void info(T msg = "INFO", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[INFO] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void info(std::ofstream &logfile, T msg = "INFO", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[INFO] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[INFO] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }

    template<typename T>
    static void ok(T msg = "OK", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[OK] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void ok(std::ofstream &logfile, T msg = "OK", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[OK] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[OK] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }

    template<typename T>
    static void test(T msg = "TEST", bool Fseparator = false, bool Lseparator = true){ // console output
        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[TEST] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
    template<typename T>
    static void test(std::ofstream &logfile, T msg = "TEST", bool Fseparator = false, bool Lseparator = true){ // console & file output
        if(Fseparator) logfile << "=======================================" << std::endl;
        logfile << "[TEST] " << msg << std::endl;
        if(Lseparator) logfile << "=======================================" << std::endl;

        if(Fseparator) std::cout << "=======================================" << std::endl;
        std::cout << "[TEST] " << msg << std::endl;
        if(Lseparator) std::cout << "=======================================" << std::endl;
    }
};