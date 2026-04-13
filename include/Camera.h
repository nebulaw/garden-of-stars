#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

class Camera {
public:
  void setViewport(int width, int height);
  void setPerspective(float fovDegrees, float nearPlanes, float farPlane);

  void setPosition(const glm::vec3 &position);
  void setTarget(const glm::vec3 &target);

  [[nodiscard]] const glm::vec3 &position() const noexcept;
  [[nodiscard]] const glm::vec3 &target() const noexcept;

  [[nodiscard]] const glm::mat4 viewMatrix() const;
  [[nodiscard]] const glm::mat4 projectionMatrix() const;

private:
  glm::vec3 position_ = glm::vec3(0.0f, 0.0f, 2.0f);
  glm::vec3 target_ = glm::vec3(0.0f, 0.0f, 0.0f);

  float fovDegrees_ = 45.0f;
  float nearPlane_ = 0.1f;
  float farPlane_ = 100.0f;
  float aspectRatio_ = 1.0f;
};
