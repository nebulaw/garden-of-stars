#include "Camera.hpp"

#include <algorithm>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

void Camera::setViewport(int width, int height) {
  const int safeWidth = std::max(width, 1);
  const int safeHeight = std::max(height, 1);
  aspectRatio_ = static_cast<float>(safeWidth) / static_cast<float>(safeHeight);
}
void Camera::setPerspective(float fovDegrees, float nearPlane, float farPlane) {
  fovDegrees_ = fovDegrees;
  nearPlane_ = nearPlane;
  farPlane_ = farPlane;
}
void Camera::setPosition(const glm::vec3 &position) { position_ = position; }
void Camera::setTarget(const glm::vec3 &target) { target_ = target; }

const glm::vec3 &Camera::position() const noexcept { return position_; }
const glm::vec3 &Camera::target() const noexcept { return target_; }

const glm::mat4 Camera::viewMatrix() const {
  return glm::lookAt(position_, target_, glm::vec3(1.0f, 0.0f, 0.0f));
}
const glm::mat4 Camera::projectionMatrix() const {
  return glm::perspective(glm::radians(fovDegrees_), aspectRatio_, nearPlane_,
                          farPlane_);
}
