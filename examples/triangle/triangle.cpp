#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "shader.hpp"
#include "batcher.hpp"
#include <filesystem>
#include <iostream>
#include <array>
constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

void frameBufferSizeCallback(GLFWwindow *window, int width, int height) {
  (void)window;
  glViewport(0, 0, width, height);
}

int main() {
  if (!glfwInit()) {
    std::cerr << "Unable to initialize GLFW\n";
    return 1;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window =
      glfwCreateWindow(WIDTH, HEIGHT, "TinyGL - Triangle", nullptr, nullptr);
  if (window == nullptr) {
    std::cerr << "Unable to create GLFW window\n";
    glfwTerminate();
    return 1;
  }

  glfwMakeContextCurrent(window);
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cerr << "Failed to initialize GLAD\n";
    glfwDestroyWindow(window);
    glfwTerminate();
    return 1;
  }

  glViewport(0, 0, WIDTH, HEIGHT);
  glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);

std::array<Vertex, 4> square = {{
    { 0.5f,  0.5f}, // top right
    { 0.5f, -0.5f}, // bottom right
    {-0.5f, -0.5f}, // bottom left
    {-0.5f,  0.5f}  // top left
}};

  Batcher batcher(1000);

  {
    const std::filesystem::path resDir =
        std::filesystem::exists("res/shaders/vertex.vert")
            ? std::filesystem::path("res")
            : std::filesystem::path(TRIANGLE_RES_DIR);

    TinyGl::Shader shader(resDir / "shaders/vertex.vert",
                          resDir / "shaders/fragment.frag");

    while (!glfwWindowShouldClose(window)) {
      glClearColor(0.11f, 0.12f, 0.16f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      shader.use();
      batcher.begin();
      batcher.push(square);
      batcher.end();
      glfwSwapBuffers(window);
      glfwPollEvents();
    }
  }
  glfwDestroyWindow(window);
  glfwTerminate();
  return 0;
}
