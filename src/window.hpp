#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "src/loader.hpp"
#include "src/helper.hpp"

#include "lib/Keyboard.hpp"
#include "lib/Image.h"
#include "lib/initializer.hpp"

void FuncMouseEvents(GLFWwindow* window, int button, int action, int mods);

GLFWwindow* window;
std::string& WinName = PS::WINDOW::NAME;
int& WIDTH = PS::WINDOW::WIDTH;
int& HEIGHT = PS::WINDOW::HEIGHT;
const char*& iconPath = PS::WINDOW::ICONPATH;
int& SETWIN = PS::WINDOW::SET;

namespace PS{
    class INIT : public PSInit{
    public:
        static int Start(){
            //Initialization
            int resultInit = PSInit::Initialization();
            if(resultInit != RENDERER_OK){
                PSLOG::error("Initialization Failed");
                return resultInit;
            }
            //Variables & File System
            FuncDirCreate("PSLOG");
            std::ofstream hisen("PSLOG/renderer.log");
            hisen << std::unitbuf;

            // -- register error -- 
            glfwSetErrorCallback([](int error, const char* description) {
                std::cout << "GLFW Error: " << description << std::endl;
            });

            // -- glfw --
            if(!glfwInit()){
                PSLOG::error(hisen, "GLFW Failed");
                PS::CLEAN::ErrorCleanUp("GLFW Failed");
                return -1;
            }
            PSLOG::start(hisen, "GLFW Passed");

            // -- Legacy OpenGL 2.1 --
            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

            // -- window -- 
            window = glfwCreateWindow(WIDTH, HEIGHT, WinName.c_str(), NULL, NULL);
            if(!window){
                PS::CLEAN::ErrorCleanUp("Window Creation Failed");
                return -2;
            }
            PSLOG::start(hisen, "Window Created!");

            glfwMakeContextCurrent(window);
            PSLOG::info(hisen, "Made Context Current");

            // -- opengl --
            const char* glVersion = (const char*)glGetString(GL_VERSION);
            const char* glVendor = (const char*)glGetString(GL_VENDOR);
            const char* glRenderer = (const char*)glGetString(GL_RENDERER);

            PSLOG::info(hisen, glVersion);
            PSLOG::info(hisen, glVendor);
            PSLOG::info(hisen, glRenderer);

            // -- glew --
            if(glewInit() != GLEW_OK){
                PS::CLEAN::ErrorCleanUp("GLEW Failed");
                return -3;
            }
            PSLOG::start(hisen, "GLEW Initialized");

            // -- window icon --
            GLFWimage WinIcon;
            WinIcon.pixels = stbi_load(iconPath, &WinIcon.width, &WinIcon.height, 0, 4);
            if(!WinIcon.pixels){
                msgBoxA("Cannot Load Window Icon");
            }
            else{
                glfwSetWindowIcon(window, 1, &WinIcon);
                stbi_image_free(WinIcon.pixels);
            }

            // -- others --
            glfwSwapInterval(PS::state.Vsync);
            glfwSetMouseButtonCallback(window, FuncMouseEvents);

            glViewport(0, 0, WIDTH, HEIGHT);
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            glOrtho(-WIDTH / 2.0f, WIDTH / 2.0f, -HEIGHT / 2.0f, HEIGHT / 2.0f, 1.0f, 1.0f);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();

            // while(!glfwWindowShouldClose(window)){
            //     glClearColor(PSData::color.r, PSData::color.g, PSData::color.b, PSData::color.a);
            //     glClear(GL_COLOR_BUFFER_BIT);

            //     FuncKeyEvents(window);

            //     glfwSwapBuffers(window);
            //     glfwPollEvents();
            // }

            hisen.close();
            return RENDERER_OK;
        }
    };
};

void FuncMouseEvents(GLFWwindow* window, int button, int action, int mods){
    if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS){
        PS::color.r = 1.0f;
        PS::color.g = 0.0f;
        PS::color.b = 0.0f;
        PS::state.Vsync = false;
        glfwSwapInterval(PS::state.Vsync);
    }
    if(button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS){
        PS::color.r = 0.0f;
        PS::color.g = 1.0f;
        PS::color.b = 0.0f;
        PS::state.Vsync = true;
        glfwSwapInterval(PS::state.Vsync);
    }
}