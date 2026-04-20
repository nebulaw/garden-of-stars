#include "Window.hpp"

#include <stdexcept>
#include <cstdio>
#include <glad/glad.h>
#include <glfw/glfw3.h>

Window::Window(const Config &config)
    : width_(config.width), height_(config.height) {
  glfwSetErrorCallback(glfwErrorCallback);

  if (!glfwInit()) {
    throw std::runtime_error("GLFW Error while initializing");
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

  handle_ = glfwCreateWindow(config.width, config.height, config.title.c_str(),
                             nullptr, nullptr);
  if (handle_ == NULL) {
    glfwTerminate();
    throw std::runtime_error("Failed to create GLFW window!");
  }

  glfwMakeContextCurrent(handle_);
  glfwSwapInterval(config.vsync ? 1 : 0);

  glfwSetWindowUserPointer(handle_, this);
  glfwSetFramebufferSizeCallback(handle_, framebufferSizeCallback);

  if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
    throw std::runtime_error("Failed to initialize GLAD!");
  }

  glfwGetFramebufferSize(handle_, &width_, &height_);
}

Window::~Window() {
  if (handle_) {
    glfwDestroyWindow(handle_);
  }
  glfwTerminate();
}

bool Window::shouldClose() const { return glfwWindowShouldClose(handle_); }
int Window::getKey(int key) const { return glfwGetKey(handle_, key); }
void Window::pollEvents() const { glfwPollEvents(); }
void Window::setShouldClose() const { glfwSetWindowShouldClose(handle_, 1); }
void Window::swapBuffers() const { glfwSwapBuffers(handle_); }

float Window::aspectRatio() const {
  if (height_ == 0) {
    return 1.0f;
  }
  return static_cast<float>(width_) / static_cast<float>(height_);
}

void Window::setResizeCallback(ResizeCallback cb) { onResize_ = std::move(cb); }
void Window::framebufferSizeCallback(GLFWwindow *handle, int width,
                                     int height) {
  glViewport(0, 0, width, height);

  auto *self = static_cast<Window *>(glfwGetWindowUserPointer(handle));
  self->width_ = width;
  self->height_ = height;
  if (self->onResize_) {
    self->onResize_(width, height);
  }
}

void Window::glfwErrorCallback(int code, const char *description) {
  std::fprintf(stderr, "GLFW error %d: %s\n", code, description);
}
