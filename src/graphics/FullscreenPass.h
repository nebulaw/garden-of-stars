#pragma once

#include <glad/glad.h>

namespace aleph {

class FullscreenPass {
public:
    FullscreenPass();
    ~FullscreenPass();

    FullscreenPass(const FullscreenPass&) = delete;
    FullscreenPass& operator=(const FullscreenPass&) = delete;
    FullscreenPass(FullscreenPass&& other) noexcept;
    FullscreenPass& operator=(FullscreenPass&& other) noexcept;

    void draw() const noexcept;

private:
    GLuint m_vao = 0;
};

}  // namespace aleph
