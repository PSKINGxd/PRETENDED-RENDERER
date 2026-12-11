#pragma once

#include <string>

#include "GLFW/glfw3.h"
#include "lib/Image.h"

namespace PS{
    class WINDOW{
    public:
        inline static const char* ICONPATH = "Asset/icon.png"; // Icon Path
        inline static std::string NAME = "PRETENDED RENDERER"; // Renderer Name
        inline static int WIDTH = 800; /* Screen Dimenstions: Width */
        inline static int HEIGHT = 600;/* Screen Dimenstions: Height*/

        static void FuncFrameBuffer(GLFWwindow* window, Image &image){ // Image Resizer Framebuffer
            int winW, winH;
            glfwGetFramebufferSize(window, &winW, &winH);
            glViewport(0, 0, winW, winH);
            image.setScreenSize(winW, winH);
        }
    };
}

