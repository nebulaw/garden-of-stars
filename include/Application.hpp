#pragma once

#include "Camera.hpp"
#include "Window.hpp"

#include <memory>

#define GOS_ASSET_PATH "assets"

struct GLFWwindow;
class Shader;

class Application {
public:
  Application();
  ~Application();

  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;

  int run();

private:
  void initScene();
  void processInput();
  void renderFrame();
  void destroy() noexcept;

  static void frambufferSizeCallback(GLFWwindow *window, int width, int height);

  std::unique_ptr<Window> window_ = nullptr;

  unsigned int vao_ = 0;
  unsigned int vbo_ = 0;
  unsigned int ebo_ = 0;

  std::unique_ptr<Shader> shader_;

  bool reloadWasDown_ = false;

  Camera camera_;
};
