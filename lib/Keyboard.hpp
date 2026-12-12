#pragma once

#include <GLFW/glfw3.h>
#include "src/helper.hpp"

float& red = PS::color.r;
float& green = PS::color.g;
float& blue = PS::color.b;

void FuncKeyEvents(GLFWwindow* window){
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
        red = 1.0f;
        green = 0.0f;
        blue = 0.0f;
    }
    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        red = 1.0f;
        green = 1.0f;
        blue = 0.0f;
    }
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
        red = 1.0f;
        green= 0.0f;
        blue = 1.0f;
    }
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
        red = 0.0f;
        green = 0.0f;
        blue  = 1.0f;
    }
    if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS){
        red = 0.0f;
        green = 0.0f;
        blue  = 0.0f;
    }
    
}