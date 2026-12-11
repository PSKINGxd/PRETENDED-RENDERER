#include <chrono>
#include <string>

struct FPSCounter{

    std::chrono::steady_clock::time_point lastTime = std::chrono::steady_clock::now();

    int frames = 0;
    int fps = 0;

    void update(GLFWwindow* window, const char* title){

        frames++;

        auto currentTime = std::chrono::steady_clock::now();

        float elapsed = std::chrono::duration<float>(currentTime - lastTime).count();

        if(elapsed >= 1.0f){

            fps = static_cast<int>(frames / elapsed);;

            std::string newTitle = std::string(title) + " | FPS: " + std::to_string(fps);

            glfwSetWindowTitle(window, newTitle.c_str());

            frames = 0;
            lastTime = currentTime;
        }
    }
};