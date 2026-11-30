#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include <iostream>

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;


void frameBufferSizeCallback(GLFWwindow* window, int width, int height)
{
    glViewport(0,0,width,height);
}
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
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr<<"Failed t initialize glad\n";
        return 1;
    }
    glViewport(0,0,WIDTH, HEIGHT);
    
    glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);  

    while (!glfwWindowShouldClose(window)) {
        glClearColor(1, 1, 1, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}