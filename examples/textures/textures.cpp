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
        std::filesystem::exists("res/crate.png")
            ? std::filesystem::path("res/crate.png")
            : std::filesystem::path("examples/textures/res/crate.png");

    TinyGl::Texture crateTex(texPath);
    crateTex.setFilterMode(TinyGl::TextureFilter::LinearMipmapLinear, TinyGl::TextureFilter::Linear);

    TinyGl::Rectangle texturedRect({100.0f, 60.0f}, 240, 200, TinyGl::Color::Yellow); //tinted
    texturedRect.setTexture(crateTex);

    TinyGl::Triangle texturedTri({580.0f, 60.0f}, {700.0f, 260.0f}, {460.0f, 260.0f}, TinyGl::Color::White);
    texturedTri.setTexture(crateTex);

    TinyGl::Rectangle solidRect({100.0f, 320.0f}, 240, 200, TinyGl::Color::Teal);
    TinyGl::Triangle solidTri({580.0f, 320.0f}, {700.0f, 520.0f}, {460.0f, 520.0f}, TinyGl::Color::Orange);

    while (!glfwWindowShouldClose(window)) {
      renderer.clear(TinyGl::Color::Grey);
      renderer.startDrawing();
      renderer.draw(texturedRect);
      renderer.draw(texturedTri);
      renderer.draw(solidRect);
      renderer.draw(solidTri);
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
