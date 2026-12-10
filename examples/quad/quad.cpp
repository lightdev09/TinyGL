#include "GLFW/glfw3.h"
#include <tinygl/tinygl.hpp>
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

    TinyGl::Rectangle rect({20,30},50,50,TinyGl::Color::Red);

    while (!glfwWindowShouldClose(window)) {
      renderer.clear(TinyGl::Color::Grey);
      renderer.startDrawing();
      renderer.draw(rect);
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
