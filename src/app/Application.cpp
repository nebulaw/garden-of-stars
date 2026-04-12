#include "app/Application.h"

#include <stdexcept>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/ext/matrix_transform.hpp>

#include "core/Log.h"
#include "core/Time.h"
#include "graphics/Camera.h"
#include "graphics/Framebuffer.h"
#include "graphics/FullscreenPass.h"
#include "graphics/Mesh.h"
#include "graphics/Program.h"
#include "scene/ChamberGenerator.h"

namespace aleph {

namespace {

void glfwErrorCallback(int code, const char* description) {
    log::error("GLFW error (" + std::to_string(code) + "): " + description);
}

void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    auto* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app != nullptr) {
        app->resizeFramebuffer(width, height);
    }
}

void scrollCallback(GLFWwindow* window, double, double yOffset) {
    auto* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app != nullptr) {
        app->onScroll(yOffset);
    }
}

}  // namespace

Application::Application() {
    initWindow();
    initGL();
    initResources();
}

Application::~Application() {
    shutdown();
}

void Application::run() {
    while (!glfwWindowShouldClose(m_window)) {
        Time::tick();
        handleInput();

        if (m_reloadRequested) {
            reloadShaders();
            m_reloadRequested = false;
        }

        renderFrame();
        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}

void Application::initWindow() {
    glfwSetErrorCallback(glfwErrorCallback);

    if (glfwInit() != GLFW_TRUE) {
        throw std::runtime_error("Failed to initialize GLFW.");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GLFW_TRUE);
    glfwWindowHint(GLFW_SRGB_CAPABLE, GLFW_FALSE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);

    m_window = glfwCreateWindow(m_windowWidth, m_windowHeight, "THE ALEPH", nullptr, nullptr);
    if (m_window == nullptr) {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window.");
    }

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);
    glfwSetWindowUserPointer(m_window, this);
    glfwSetFramebufferSizeCallback(m_window, framebufferSizeCallback);
    glfwSetScrollCallback(m_window, scrollCallback);
}

void Application::initGL() {
    if (gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)) == 0) {
        throw std::runtime_error("Failed to initialize GLAD.");
    }

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    int framebufferWidth = 0;
    int framebufferHeight = 0;
    glfwGetFramebufferSize(m_window, &framebufferWidth, &framebufferHeight);
    resizeFramebuffer(framebufferWidth, framebufferHeight);

    log::info("OpenGL renderer initialized.");
    log::info(std::string("Renderer: ") + reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    log::info(std::string("Version: ") + reinterpret_cast<const char*>(glGetString(GL_VERSION)));
}

void Application::initResources() {
    m_camera = std::make_unique<Camera>();
    m_camera->setTarget(m_alephCenter);
    m_camera->setViewport(m_windowWidth, m_windowHeight);
    m_fullscreenPass = std::make_unique<FullscreenPass>();
    m_hdrFramebuffer = std::make_unique<Framebuffer>(m_windowWidth, m_windowHeight);
    m_bloomFramebufferA = std::make_unique<Framebuffer>(m_windowWidth / 2, m_windowHeight / 2);
    m_bloomFramebufferB = std::make_unique<Framebuffer>(m_windowWidth / 2, m_windowHeight / 2);
    m_chamberMesh = std::make_unique<Mesh>(ChamberGenerator::build());
    reloadShaders();
}

void Application::renderFrame() {
    const float timeSeconds = static_cast<float>(Time::elapsedSeconds());
    updateCamera(static_cast<float>(Time::deltaSeconds()));

    m_hdrFramebuffer->bind();
    glViewport(0, 0, m_hdrFramebuffer->width(), m_hdrFramebuffer->height());
    glClearColor(0.01f, 0.01f, 0.012f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const glm::mat4 model = glm::mat4(1.0f);
    const glm::mat4 view = m_camera->viewMatrix();
    const glm::mat4 projection = m_camera->projectionMatrix();
    const glm::mat3 normalMatrix = glm::mat3(glm::transpose(glm::inverse(model)));
    const glm::mat4 invViewProjection = glm::inverse(projection * view);

    m_chamberProgram->use();
    m_chamberProgram->setUniformMat4("uModel", model);
    m_chamberProgram->setUniformMat4("uView", view);
    m_chamberProgram->setUniformMat4("uProjection", projection);
    m_chamberProgram->setUniformMat3("uNormalMatrix", normalMatrix);
    m_chamberProgram->setUniform("uCameraPosition", m_camera->position());
    m_chamberProgram->setUniform("uAlephCenter", m_alephCenter);
    m_chamberMesh->draw();

    glBindTexture(GL_TEXTURE_2D, m_volumeDepthCopy);
    glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, m_hdrFramebuffer->width(), m_hdrFramebuffer->height());

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

    m_sceneProgram->use();
    m_sceneProgram->setUniform("uResolution", static_cast<float>(m_hdrFramebuffer->width()), static_cast<float>(m_hdrFramebuffer->height()));
    m_sceneProgram->setUniform("uTime", timeSeconds);
    m_sceneProgram->setUniform("uCameraPosition", m_camera->position());
    m_sceneProgram->setUniform("uAlephCenter", m_alephCenter);
    m_sceneProgram->setUniform("uAlephRadius", m_alephRadius);
    m_sceneProgram->setUniform("uRecursionIterations", m_recursionIterations);
    m_sceneProgram->setUniform("uRecursionGain", m_recursionGain);
    m_sceneProgram->setUniform("uDebugMode", m_debugMode);
    m_sceneProgram->setUniformMat4("uInvViewProjection", invViewProjection);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_volumeDepthCopy);
    m_sceneProgram->setUniform("uSceneDepth", 1);
    m_fullscreenPass->draw();

    glDisable(GL_BLEND);

    renderBloom();

    Framebuffer::bindDefault();
    glViewport(0, 0, m_windowWidth, m_windowHeight);
    glClear(GL_COLOR_BUFFER_BIT);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_hdrFramebuffer->colorTexture());
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_bloomFramebufferA->colorTexture());

    m_tonemapProgram->use();
    m_tonemapProgram->setUniform("uHDRColor", 0);
    m_tonemapProgram->setUniform("uBloomColor", 1);
    m_tonemapProgram->setUniform("uBloomStrength", m_bloomStrength);
    m_fullscreenPass->draw();

    glEnable(GL_DEPTH_TEST);
}

void Application::handleInput() {
    static bool wasReloadPressed = false;
    const bool isReloadPressed = glfwGetKey(m_window, GLFW_KEY_R) == GLFW_PRESS;
    if (isReloadPressed && !wasReloadPressed) {
        m_reloadRequested = true;
    }
    wasReloadPressed = isReloadPressed;

    setDebugModeFromInput();

    const bool orbitPressed = glfwGetMouseButton(m_window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    double cursorX = 0.0;
    double cursorY = 0.0;
    glfwGetCursorPos(m_window, &cursorX, &cursorY);
    if (orbitPressed) {
        if (m_orbiting) {
            const float deltaX = static_cast<float>(cursorX - m_lastCursorX);
            const float deltaY = static_cast<float>(cursorY - m_lastCursorY);
            m_camera->orbit(-deltaX * 0.0065f, deltaY * 0.0055f);
        }
        m_orbiting = true;
    } else {
        m_orbiting = false;
    }
    m_lastCursorX = cursorX;
    m_lastCursorY = cursorY;

    if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(m_window, GLFW_TRUE);
    }
}

void Application::reloadShaders() {
    auto bloomExtractProgram = std::make_unique<Program>(
        std::filesystem::path(ALEPH_ASSET_DIR) / "shaders" / "fullscreen.vert",
        std::filesystem::path(ALEPH_ASSET_DIR) / "shaders" / "post_bloom_extract.frag");

    auto bloomBlurProgram = std::make_unique<Program>(
        std::filesystem::path(ALEPH_ASSET_DIR) / "shaders" / "fullscreen.vert",
        std::filesystem::path(ALEPH_ASSET_DIR) / "shaders" / "post_bloom_blur.frag");

    auto chamberProgram = std::make_unique<Program>(
        std::filesystem::path(ALEPH_ASSET_DIR) / "shaders" / "chamber.vert",
        std::filesystem::path(ALEPH_ASSET_DIR) / "shaders" / "chamber.frag");

    auto sceneProgram = std::make_unique<Program>(
        std::filesystem::path(ALEPH_ASSET_DIR) / "shaders" / "fullscreen.vert",
        std::filesystem::path(ALEPH_ASSET_DIR) / "shaders" / "aleph_composite.frag");

    auto tonemapProgram = std::make_unique<Program>(
        std::filesystem::path(ALEPH_ASSET_DIR) / "shaders" / "fullscreen.vert",
        std::filesystem::path(ALEPH_ASSET_DIR) / "shaders" / "post_tonemap.frag");

    m_bloomExtractProgram = std::move(bloomExtractProgram);
    m_bloomBlurProgram = std::move(bloomBlurProgram);
    m_chamberProgram = std::move(chamberProgram);
    m_sceneProgram = std::move(sceneProgram);
    m_tonemapProgram = std::move(tonemapProgram);
    log::info("Shaders reloaded.");
}

void Application::resizeFramebuffer(int width, int height) {
    if (width <= 0 || height <= 0) {
        return;
    }

    m_windowWidth = width;
    m_windowHeight = height;

    if (m_hdrFramebuffer != nullptr) {
        m_hdrFramebuffer->resize(width, height);
    }

    const int bloomWidth = width / 2;
    const int bloomHeight = height / 2;
    if (m_bloomFramebufferA != nullptr) {
        m_bloomFramebufferA->resize(bloomWidth, bloomHeight);
    }
    if (m_bloomFramebufferB != nullptr) {
        m_bloomFramebufferB->resize(bloomWidth, bloomHeight);
    }

    resizeVolumeDepthCopy(width, height);

    if (m_camera != nullptr) {
        m_camera->setViewport(width, height);
    }
}

void Application::onScroll(double yOffset) {
    if (m_camera != nullptr) {
        m_camera->dolly(static_cast<float>(yOffset));
    }
}

void Application::updateCamera(float deltaSeconds) {
    if (m_camera != nullptr) {
        if (m_cinematicDriftEnabled && !m_orbiting) {
            const float t = static_cast<float>(Time::elapsedSeconds());
            const float yawOffset = 0.045f * std::sin(t * 0.17f) + 0.018f * std::sin(t * 0.53f + 0.8f);
            const float pitchOffset = 0.024f * std::sin(t * 0.21f + 1.4f);
            const float distanceOffset = 0.16f * std::sin(t * 0.12f + 0.5f);
            const glm::vec3 targetOffset(
                0.08f * std::sin(t * 0.19f),
                0.05f * std::sin(t * 0.14f + 2.0f),
                0.06f * std::cos(t * 0.16f + 0.7f));
            m_camera->setDrift(yawOffset, pitchOffset, distanceOffset, targetOffset);
        }
        m_camera->update(deltaSeconds);
    }
}

void Application::setDebugModeFromInput() {
    if (glfwGetKey(m_window, GLFW_KEY_1) == GLFW_PRESS) {
        m_debugMode = 0;
    } else if (glfwGetKey(m_window, GLFW_KEY_2) == GLFW_PRESS) {
        m_debugMode = 1;
    } else if (glfwGetKey(m_window, GLFW_KEY_3) == GLFW_PRESS) {
        m_debugMode = 2;
    } else if (glfwGetKey(m_window, GLFW_KEY_4) == GLFW_PRESS) {
        m_debugMode = 3;
    } else if (glfwGetKey(m_window, GLFW_KEY_5) == GLFW_PRESS) {
        m_debugMode = 4;
    } else if (glfwGetKey(m_window, GLFW_KEY_6) == GLFW_PRESS) {
        m_debugMode = 5;
    }
}

void Application::renderBloom() {
    m_bloomFramebufferA->bind();
    glViewport(0, 0, m_bloomFramebufferA->width(), m_bloomFramebufferA->height());
    glClear(GL_COLOR_BUFFER_BIT);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_hdrFramebuffer->colorTexture());
    m_bloomExtractProgram->use();
    m_bloomExtractProgram->setUniform("uHDRColor", 0);
    m_fullscreenPass->draw();

    constexpr int kBlurPasses = 4;
    bool horizontal = true;
    bool firstPass = true;
    for (int i = 0; i < kBlurPasses; ++i) {
        Framebuffer* target = horizontal ? m_bloomFramebufferB.get() : m_bloomFramebufferA.get();
        Framebuffer* source = firstPass ? m_bloomFramebufferA.get() : (horizontal ? m_bloomFramebufferA.get() : m_bloomFramebufferB.get());

        target->bind();
        glViewport(0, 0, target->width(), target->height());
        glClear(GL_COLOR_BUFFER_BIT);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, source->colorTexture());
        m_bloomBlurProgram->use();
        m_bloomBlurProgram->setUniform("uSource", 0);
        m_bloomBlurProgram->setUniform("uTexelSize", 1.0f / static_cast<float>(target->width()), 1.0f / static_cast<float>(target->height()));
        m_bloomBlurProgram->setUniform("uHorizontal", horizontal ? 1 : 0);
        m_fullscreenPass->draw();

        horizontal = !horizontal;
        firstPass = false;
    }
}

void Application::resizeVolumeDepthCopy(int width, int height) {
    if (m_volumeDepthCopy == 0) {
        glGenTextures(1, &m_volumeDepthCopy);
    }

    glBindTexture(GL_TEXTURE_2D, m_volumeDepthCopy);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

void Application::shutdown() noexcept {
    m_tonemapProgram.reset();
    m_sceneProgram.reset();
    m_chamberProgram.reset();
    m_bloomBlurProgram.reset();
    m_bloomExtractProgram.reset();
    m_chamberMesh.reset();
    m_bloomFramebufferB.reset();
    m_bloomFramebufferA.reset();
    m_hdrFramebuffer.reset();
    m_fullscreenPass.reset();
    m_camera.reset();

    if (m_volumeDepthCopy != 0) {
        glDeleteTextures(1, &m_volumeDepthCopy);
        m_volumeDepthCopy = 0;
    }

    if (m_window != nullptr) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }

    glfwTerminate();
}

}  // namespace aleph
