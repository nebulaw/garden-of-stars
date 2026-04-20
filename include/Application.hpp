#pragma once

#include "Camera.hpp"
#include "Time.hpp"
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

  std::unique_ptr<Window> window_ = nullptr;
  std::unique_ptr<Shader> shader_ = nullptr;
  Camera camera_;
  Time time_;

  unsigned int vao_ = 0;
  unsigned int vbo_ = 0;
  unsigned int ebo_ = 0;

  bool reloadWasDown_ = false;
};
