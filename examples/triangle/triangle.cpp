#include "GLFW/glfw3.h"
#include <exception>
#include "tinygl.hpp"
#include <array>
#include <iostream>
constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

void frameBufferSizeCallback(GLFWwindow *window, int width, int height) {
  auto *renderer =
      static_cast<TinyGl::Renderer *>(glfwGetWindowUserPointer(window));
  if (renderer) {
    renderer->setViewport(width, height);
  }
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
  glfwSwapInterval(1);
  int fbWidth{}, fbHeight{};
  glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
  try {
    TinyGl::Renderer renderer((TinyGl::GLLoader)glfwGetProcAddress, fbWidth,
                              fbHeight);
    glfwSetWindowUserPointer(window, &renderer);
    glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);
    std::array<Vertex, 3> triangle = {{
        { 0.0f,  0.5f, 1.0f, 0.25f, 0.35f}, // top 
        { 0.5f, -0.5f, 0.2f, 0.85f, 0.65f}, // bottom right 
        {-0.5f, -0.5f, 0.25f, 0.55f, 1.0f}  // bottom left 
    }};
    while (!glfwWindowShouldClose(window)) {
      renderer.clear(0.11f, 0.12f, 0.16f, 1.0f);
      renderer.startDrawing();
      renderer.drawTri(triangle);
      renderer.endDrawing();
      glfwSwapBuffers(window);
      glfwPollEvents();
    }
  } catch (const std::exception &e) {
    std::cerr<<e.what()<<"\n";
    glfwDestroyWindow(window);
    glfwTerminate();
    return 1;
  }
  glfwDestroyWindow(window);
  glfwTerminate();
  return 0;
}
