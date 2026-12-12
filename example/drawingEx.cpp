#include "PSRenderer_API.h"

int main(){
    PS::INIT::Start(); // Initialize all GLFW & GLEW

    while(!glfwWindowShouldClose(window)){
        glClearColor(PS::color.r, PS::color.g, PS::color.b, PS::color.a); // Clear Colors
        glClear(GL_COLOR_BUFFER_BIT); // Clear Screen

        PS::Draw::Triangle(200, 200, 100.0f);
        PS::Draw::Circle(300, 300, 50.0f);
        PS::Draw::Line(100, 100, 500, 500);
        PS::Draw::Point(400, 300);
        PS::Draw::Rectangle(100, 100, 150, 100);
        PS::Draw::Square(400, 200, 100);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    PS::CLEAN::CleanUp(window); // cleanup everything
}