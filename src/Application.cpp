#include "Application.h"
#include "Shader.h"

#include <cstddef>
#include <random>
#include <cmath>
#include <cstdio>
#include <exception>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <filesystem>
#include <memory>
#include <stdexcept>

float vertices[] = {
    // positions          // colors
    -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, // 0
    0.5f,  -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, // 1
    0.5f,  0.5f,  -0.5f, 0.0f, 0.0f, 1.0f, // 2
    -0.5f, 0.5f,  -0.5f, 1.0f, 1.0f, 0.0f, // 3
    -0.5f, -0.5f, 0.5f,  1.0f, 0.0f, 1.0f, // 4
    0.5f,  -0.5f, 0.5f,  0.0f, 1.0f, 1.0f, // 5
    0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 1.0f, // 6
    -0.5f, 0.5f,  0.5f,  0.2f, 0.2f, 0.2f  // 7
};

unsigned int indices[] = {
    // back face
    0, 1, 2, 2, 3, 0,
    // front face
    4, 5, 6, 6, 7, 4,
    // left face
    7, 4, 0, 0, 3, 7,
    // right face
    6, 5, 1, 1, 2, 6,
    // bottom face
    4, 5, 1, 1, 0, 4,
    // top face
    7, 6, 2, 2, 3, 7};

float COUNTER = 0.0;

glm::vec3 cubePositions[] = {
    glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f),
    glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f),
    glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f),
    glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f),
};

Application::Application() {
  initWindow();
  initGL();
  initScene();
}

Application::~Application() { cleanup(); }

int Application::run() {
  while (!glfwWindowShouldClose(window_)) {
    processInput();
    renderFrame();
    glfwSwapBuffers(window_);
    glfwPollEvents();
  }
  return 0;
}

void Application::initWindow() {
  if (!glfwInit()) {
    throw std::runtime_error("Failed to initialize GLFW!");
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

  window_ = glfwCreateWindow(400, 320, "Garden of Stars", NULL, NULL);
  if (window_ == NULL) {
    glfwTerminate();
    throw std::runtime_error("Failed to create GLFW window!");
  }

  glfwMakeContextCurrent(window_);
  glfwSetFramebufferSizeCallback(window_, frambufferSizeCallback);
}

void Application::initGL() {
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    throw std::runtime_error("Failed to initialize GLAD!");
  }

  int framebufferWidth = 0;
  int framebufferHeight = 0;
  glfwGetFramebufferSize(window_, &framebufferWidth, &framebufferHeight);
  frambufferSizeCallback(window_, framebufferWidth, framebufferHeight);

  camera_.setViewport(framebufferWidth, framebufferHeight);
  camera_.setPerspective(45.0f, 0.1f, 100.0f);
  camera_.setPosition(glm::vec3(0.0f, 0.0f, 2.0f));
  camera_.setTarget(glm::vec3(0.0f, 0.0f, 0.0f));
}

void Application::initScene() {
  glGenVertexArrays(1, &vao_);
  glGenBuffers(1, &vbo_);
  glGenBuffers(1, &ebo_);

  glBindVertexArray(vao_);

  glBindBuffer(GL_ARRAY_BUFFER, vbo_);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  glEnable(GL_DEPTH_TEST);

  std::random_device rd;
  std::mt19937 gen(rd());

  std::uniform_real_distribution<float> distX(-5.0f, 5.0f);
  std::uniform_real_distribution<float> distY(-3.0f, 3.0f);
  std::uniform_real_distribution<float> distZ(-15.0f, -2.0f);

  for (auto &pos : cubePositions) {
    pos = glm::vec3(distX(gen), distY(gen), distZ(gen));
  }

  shader_ = std::make_unique<Shader>(
      std::filesystem::path(GOS_ASSET_DIR) / "shaders" / "tria.vert",
      std::filesystem::path(GOS_ASSET_DIR) / "shaders" / "tria.frag");
}

void Application::processInput() {
  if (glfwGetKey(window_, GLFW_KEY_ESCAPE) == GLFW_PRESS ||
      glfwGetKey(window_, GLFW_KEY_Q) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window_, 1);
  }

  const bool reloadIsDown = glfwGetKey(window_, GLFW_KEY_R) == GLFW_PRESS;
  if (reloadIsDown && !reloadWasDown_) {
    try {
      shader_->reload();
    } catch (const std::exception &ex) {
      std::fprintf(stderr, "Shader reload failed: %s\n", ex.what());
    }
  }
  reloadWasDown_ = reloadIsDown;
}

void Application::renderFrame() {
  glClearColor(0.2f, 0.1f, 0.4f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  const glm::mat4 view = camera_.viewMatrix();
  const glm::mat4 proj = camera_.projectionMatrix();

  glm::mat4 trans = glm::mat4(1.0f);

  shader_->use();
  shader_->setMat4("uView", view);
  shader_->setMat4("uProjection", proj);

  glBindVertexArray(vao_);

  const std::size_t cubeCount =
      sizeof(cubePositions) / sizeof(cubePositions[0]);
  for (std::size_t i = 0; i < cubeCount; ++i) {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, cubePositions[i]);
    float angle = COUNTER + static_cast<float>(i) * 20.0f;
    model =
        glm::rotate(model, glm::radians(angle), glm::vec3(0.5f, 1.0f, 0.0f));
    shader_->setMat4("uModel", model);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, nullptr);
  }
  shader_->setMat4("uTransform", trans);
  COUNTER += 0.5f;
}

void Application::cleanup() noexcept {
  shader_.reset();

  if (vao_ != 0) {
    glDeleteVertexArrays(1, &vao_);
    vao_ = 0;
  }

  if (vbo_ != 0) {
    glDeleteBuffers(1, &vbo_);
    vbo_ = 0;
  }

  if (ebo_ != 0) {
    glDeleteBuffers(1, &ebo_);
    ebo_ = 0;
  }

  if (window_ != nullptr) {
    glfwDestroyWindow(window_);
    window_ = nullptr;
  }

  glfwTerminate();
}

void Application::frambufferSizeCallback(GLFWwindow *, int width, int height) {
  glViewport(0, 0, width, height);
}
