#include "graphics/FullscreenPass.h"

namespace aleph {

FullscreenPass::FullscreenPass() {
    glGenVertexArrays(1, &m_vao);
}

FullscreenPass::~FullscreenPass() {
    if (m_vao != 0) {
        glDeleteVertexArrays(1, &m_vao);
    }
}

FullscreenPass::FullscreenPass(FullscreenPass&& other) noexcept : m_vao(other.m_vao) {
    other.m_vao = 0;
}

FullscreenPass& FullscreenPass::operator=(FullscreenPass&& other) noexcept {
    if (this != &other) {
        if (m_vao != 0) {
            glDeleteVertexArrays(1, &m_vao);
        }
        m_vao = other.m_vao;
        other.m_vao = 0;
    }
    return *this;
}

void FullscreenPass::draw() const noexcept {
    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
}

}  // namespace aleph
