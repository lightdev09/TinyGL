#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include <iostream>

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

int main()
{
    if (!glfwInit()) {
        std::cerr<<"Unable to initialize glfw\n";
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "TinyGl", nullptr, nullptr);

    if (window == nullptr) {
        std::cerr<<"Unable to create GLFW window \n"; 
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);


    while (!glfwWindowShouldClose(window)) {
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}