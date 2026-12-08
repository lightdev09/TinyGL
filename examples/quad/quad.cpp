#include "GLFW/glfw3.h"
#include "tinygl.hpp"
#include <array>
#include <exception>
#include <iostream>

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

void frameBufferSizeCallback(GLFWwindow *window, int width, int height) {
  auto *renderer = static_cast<TinyGl::Renderer *>(glfwGetWindowUserPointer(window));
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
      glfwCreateWindow(WIDTH, HEIGHT, "TinyGL - Quad", nullptr, nullptr);
  if (window == nullptr) {
    std::cerr << "Unable to create GLFW window\n";
    glfwTerminate();
    return 1;
  }

  glfwMakeContextCurrent(window);
  glfwSwapInterval(1);

  int fbWidth{}, fbHeight{};
  glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    glfwSwapInterval(1);
  try {
    TinyGl::Renderer renderer(
        (TinyGl::GLLoader)(glfwGetProcAddress), fbWidth,
        fbHeight);
    glfwSetWindowUserPointer(window, &renderer);
    glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);

    std::array<Vertex, 4> quad = {{
        { 0.5f,  0.5f, 1.0f, 0.25f, 0.35f}, // top right 
        { 0.5f, -0.5f, 0.2f, 0.85f, 0.65f}, // bottom right 
        {-0.5f, -0.5f, 0.25f, 0.55f, 1.0f}, // bottom left 
        {-0.5f,  0.5f, 1.0f, 0.80f, 0.25f}  // top left 
    }};

    while (!glfwWindowShouldClose(window)) {
      renderer.clear(0.11f, 0.12f, 0.16f, 1.0f);
      renderer.startDrawing();
      renderer.drawQuad(quad);
      renderer.endDrawing();
      glfwSwapBuffers(window);
      glfwPollEvents();
    }
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    glfwDestroyWindow(window);
    glfwTerminate();
    return 1;
  }

  glfwDestroyWindow(window);
  glfwTerminate();
  return 0;
}
