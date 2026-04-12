#include "graphics/Camera.h"

#include <algorithm>
#include <cmath>

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>

namespace aleph {

namespace {

float smoothingAlpha(float smoothing, float deltaSeconds) {
    return 1.0f - std::exp(-smoothing * std::max(deltaSeconds, 0.0f));
}

}  // namespace

Camera::Camera() = default;

void Camera::setViewport(int width, int height) {
    if (width <= 0 || height <= 0) {
        return;
    }

    m_aspectRatio = static_cast<float>(width) / static_cast<float>(height);
}

void Camera::setTarget(const glm::vec3& target) {
    m_target = target;
}

void Camera::setDrift(float yawOffset, float pitchOffset, float distanceOffset, const glm::vec3& targetOffset) {
    m_driftYaw = yawOffset;
    m_driftPitch = pitchOffset;
    m_driftDistance = distanceOffset;
    m_driftTargetOffset = targetOffset;
}

void Camera::orbit(float deltaYaw, float deltaPitch) {
    m_targetYaw += deltaYaw;
    m_targetPitch = std::clamp(m_targetPitch + deltaPitch, -1.35f, 0.35f);
}

void Camera::dolly(float delta) {
    const float scale = std::exp(-delta * 0.12f);
    m_targetDistance = std::clamp(m_targetDistance * scale, 3.0f, 20.0f);
}

void Camera::update(float deltaSeconds) {
    const float alpha = smoothingAlpha(m_smoothing, deltaSeconds);
    m_yaw += (m_targetYaw - m_yaw) * alpha;
    m_pitch += (m_targetPitch - m_pitch) * alpha;
    m_distance += (m_targetDistance - m_distance) * alpha;
}

glm::vec3 Camera::position() const {
    const float finalYaw = m_yaw + m_driftYaw;
    const float finalPitch = std::clamp(m_pitch + m_driftPitch, -1.4f, 0.45f);
    const float finalDistance = std::max(m_distance + m_driftDistance, 2.5f);
    const glm::vec3 finalTarget = m_target + m_driftTargetOffset;
    const float cp = std::cos(finalPitch);
    const glm::vec3 offset(
        finalDistance * cp * std::sin(finalYaw),
        finalDistance * std::sin(finalPitch),
        finalDistance * cp * std::cos(finalYaw));
    return finalTarget + offset;
}

const glm::vec3& Camera::target() const noexcept {
    return m_target;
}

glm::mat4 Camera::viewMatrix() const {
    return glm::lookAt(position(), m_target + m_driftTargetOffset, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::projectionMatrix() const {
    return glm::perspective(glm::radians(m_fovDegrees), m_aspectRatio, m_nearPlane, m_farPlane);
}

}  // namespace aleph
