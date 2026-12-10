#include "GLFW/glfw3.h"
#include <exception>
#include <tinygl/tinygl.hpp>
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
    TinyGl::Triangle tri({30,50},{20,40},{60,70});
    while (!glfwWindowShouldClose(window)) {
      renderer.clear(TinyGl::Color::Grey);
      renderer.startDrawing();
      renderer.draw(tri);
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
