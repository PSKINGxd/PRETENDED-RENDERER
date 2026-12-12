#include "PSRenderer_API.h"

void draw2d(){
    glBegin(GL_TRIANGLES);
    glVertex2f(50, 0);
    glVertex2f(0, 50);
    glVertex2f(-50, -50);
    glEnd();
}

int main(){
    PS::INIT::Start(); // Initialize all GLFW & GLEW

    while(!glfwWindowShouldClose(window)) {
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glLoadIdentity();

        glColor3f(1.0f, 0.0f, 0.0f);
        PS::Draw::Triangle(400, 400, 500, 300, 300, 300);

        glColor3f(0.0f, 1.0f, 0.0f);
        PS::Draw::Circle(200, 200, 50);

        glColor3f(0.0f, 0.0f, 1.0f);
        PS::Draw::Rectangle(500, 100, 100, 100);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    PS::CLEAN::CleanUp(window); // cleanup everything
}