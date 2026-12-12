#include "PSRenderer_API.h"
#include "lib/Image.h" // for Image Class to load image in window

int main(){
    PS::INIT::Start(); // Initialize all GLFW & GLEW

    //Image
    Image photo; // Load a Image
    photo.init(PS::WINDOW::WIDTH, PS::WINDOW::HEIGHT); // Declare the Size for the Image
    photo.load("Asset/image.jpg"); // Load tha Image from this Directory

    while(!glfwWindowShouldClose(window)){
        glClearColor(PS::color.r, PS::color.g, PS::color.b, PS::color.a); // Clear Colors
        glClear(GL_COLOR_BUFFER_BIT); // Clear Screen

        PS::WINDOW::FuncFrameBuffer(window, photo); // Set Image Correctly even after the
                                                    // screen resizes(call this before drawing image)
        photo.draw(0, 0); // Draw the Image on the Screen

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    photo.shutdown(); // cleanup Image
    PS::CLEAN::CleanUp(window); // cleanup everything
}