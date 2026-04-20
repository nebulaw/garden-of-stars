#pragma once

#include <functional>
#include <string>

struct GLFWwindow;

class Window {
public:
  struct Config {
    int width = 540;
    int height = 320;
    std::string title = "Garden of Stars";
    bool vsync = true;
    bool resizable = false;
  };

  explicit Window(const Config &config);
  ~Window();

  Window(const Window &) = delete;
  Window &operator=(const Window &) = delete;
  Window(Window &&) = delete;
  Window &operator=(Window &&) = delete;

  bool shouldClose() const;
  int getKey(int KEY) const;
  void pollEvents() const;
  void setShouldClose() const;
  void swapBuffers() const;

  int width() const { return width_; }
  int height() const { return height_; }
  float aspectRatio() const;

  GLFWwindow *handle() const { return handle_; }

  using ResizeCallback = std::function<void(int width, int height)>;
  void setResizeCallback(ResizeCallback cb);

private:
  static void framebufferSizeCallback(GLFWwindow *handle, int width,
                                      int height);
  static void glfwErrorCallback(int code, const char *description);

  GLFWwindow *handle_ = nullptr;
  int width_ = 0;
  int height_ = 0;
  ResizeCallback onResize_;
};
