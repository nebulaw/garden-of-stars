#pragma once

#include <filesystem>
#include <memory>
#include <string>

#include <glm/glm.hpp>

struct GLFWwindow;

namespace aleph {

class Camera;
class Framebuffer;
class FullscreenPass;
class Mesh;
class Program;

class Application {
public:
    Application();
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;
    Application(Application&&) = delete;
    Application& operator=(Application&&) = delete;

    void run();
    void resizeFramebuffer(int width, int height);
    void onScroll(double yOffset);

private:
    void initWindow();
    void initGL();
    void initResources();
    void renderFrame();
    void handleInput();
    void reloadShaders();
    void renderBloom();
    void resizeVolumeDepthCopy(int width, int height);
    void shutdown() noexcept;
    void updateCamera(float deltaSeconds);
    void setDebugModeFromInput();

    GLFWwindow* m_window = nullptr;
    int m_windowWidth = 400;
    int m_windowHeight = 400;
    bool m_reloadRequested = false;
    bool m_orbiting = false;
    double m_lastCursorX = 0.0;
    double m_lastCursorY = 0.0;
    unsigned int m_volumeDepthCopy = 0;

    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<Framebuffer> m_hdrFramebuffer;
    std::unique_ptr<Framebuffer> m_bloomFramebufferA;
    std::unique_ptr<Framebuffer> m_bloomFramebufferB;
    std::unique_ptr<Mesh> m_chamberMesh;
    std::unique_ptr<Program> m_bloomExtractProgram;
    std::unique_ptr<Program> m_bloomBlurProgram;
    std::unique_ptr<Program> m_chamberProgram;
    std::unique_ptr<Program> m_sceneProgram;
    std::unique_ptr<Program> m_tonemapProgram;
    std::unique_ptr<FullscreenPass> m_fullscreenPass;
    glm::vec3 m_alephCenter = glm::vec3(0.0f, 1.1f, 0.0f);
    float m_alephRadius = 1.2f;
    float m_bloomStrength = 0.72f;
    int m_recursionIterations = 5;
    float m_recursionGain = 0.62f;
    bool m_cinematicDriftEnabled = true;
    int m_debugMode = 0;
};

}  // namespace aleph
