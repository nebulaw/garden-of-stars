#pragma once

#include <glad/glad.h>

namespace aleph {

class Framebuffer {
public:
    Framebuffer(int width, int height);
    ~Framebuffer();

    Framebuffer(const Framebuffer&) = delete;
    Framebuffer& operator=(const Framebuffer&) = delete;
    Framebuffer(Framebuffer&& other) noexcept;
    Framebuffer& operator=(Framebuffer&& other) noexcept;

    void bind() const noexcept;
    static void bindDefault() noexcept;
    void resize(int width, int height);

    GLuint colorTexture() const noexcept;
    GLuint depthTexture() const noexcept;
    int width() const noexcept;
    int height() const noexcept;

private:
    void createAttachments();
    void destroy() noexcept;

    GLuint m_fbo = 0;
    GLuint m_colorTexture = 0;
    GLuint m_depthTexture = 0;
    int m_width = 0;
    int m_height = 0;
};

}  // namespace aleph
