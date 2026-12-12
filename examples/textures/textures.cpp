#include "GLFW/glfw3.h"
#include <tinygl/color.hpp>
#include <tinygl/tinygl.hpp>
#include <exception>
#include <filesystem>
#include <iostream>

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

void frameBufferSizeCallback(GLFWwindow *window, int width, int height) {
  auto *renderer = static_cast<TinyGl::Renderer *>(glfwGetWindowUserPointer(window));
  if (width == 0 || height == 0) {
    return;
  }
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
      glfwCreateWindow(WIDTH, HEIGHT, "TinyGL - Textures", nullptr, nullptr);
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
    TinyGl::Renderer renderer(
        reinterpret_cast<TinyGl::GLLoader>(glfwGetProcAddress), fbWidth,
        fbHeight);
    glfwSetWindowUserPointer(window, &renderer);
    glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);

    const std::filesystem::path texPath =
        std::filesystem::exists("res/logo.png")
            ? std::filesystem::path("res/logo.png")
            : std::filesystem::path("examples/textures/res/logo.png");

    TinyGl::Texture crateTex(texPath);
    crateTex.setFilterMode(TinyGl::TextureFilter::LinearMipmapLinear, TinyGl::TextureFilter::Linear);

    while (!glfwWindowShouldClose(window)) {
      glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
      if (fbWidth == 0 || fbHeight == 0) {
        glfwWaitEvents();
        continue;
      }

      TinyGl::Rectangle texturedRect(
          {0.0f, 0.0f},
          static_cast<float>(fbWidth),
          static_cast<float>(fbHeight),
          TinyGl::Color::White);
      texturedRect.setTexture(crateTex);

      renderer.clear(TinyGl::Color::Grey);
      renderer.startDrawing();
      renderer.draw(texturedRect);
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
