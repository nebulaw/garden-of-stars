#pragma once

#include <glm/glm.hpp>

namespace aleph {

class Camera {
public:
    Camera();

    void setViewport(int width, int height);
    void setTarget(const glm::vec3& target);
    void setDrift(float yawOffset, float pitchOffset, float distanceOffset, const glm::vec3& targetOffset);
    void orbit(float deltaYaw, float deltaPitch);
    void dolly(float delta);
    void update(float deltaSeconds);

    [[nodiscard]] glm::vec3 position() const;
    [[nodiscard]] const glm::vec3& target() const noexcept;
    [[nodiscard]] glm::mat4 viewMatrix() const;
    [[nodiscard]] glm::mat4 projectionMatrix() const;

private:
    glm::vec3 m_target = glm::vec3(0.0f, 1.1f, 0.0f);
    float m_yaw = 0.55f;
    float m_pitch = -0.25f;
    float m_distance = 8.5f;
    float m_targetYaw = m_yaw;
    float m_targetPitch = m_pitch;
    float m_targetDistance = m_distance;
    float m_fovDegrees = 50.0f;
    float m_aspectRatio = 16.0f / 9.0f;
    float m_nearPlane = 0.1f;
    float m_farPlane = 100.0f;
    float m_smoothing = 10.0f;
    float m_driftYaw = 0.0f;
    float m_driftPitch = 0.0f;
    float m_driftDistance = 0.0f;
    glm::vec3 m_driftTargetOffset = glm::vec3(0.0f);
};

}  // namespace aleph
