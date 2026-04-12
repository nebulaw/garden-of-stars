#include "graphics/Shader.h"

#include <stdexcept>
#include <vector>

#include "core/FileIO.h"

namespace aleph {

Shader::Shader(GLenum stage, const std::filesystem::path& path) {
    const std::string source = fileio::preprocessShaderSource(path);
    const char* sourcePtr = source.c_str();

    m_id = glCreateShader(stage);
    glShaderSource(m_id, 1, &sourcePtr, nullptr);
    glCompileShader(m_id);

    GLint success = GL_FALSE;
    glGetShaderiv(m_id, GL_COMPILE_STATUS, &success);
    if (success == GL_FALSE) {
        GLint logLength = 0;
        glGetShaderiv(m_id, GL_INFO_LOG_LENGTH, &logLength);
        std::vector<char> logBuffer(static_cast<std::size_t>(logLength), '\0');
        glGetShaderInfoLog(m_id, logLength, nullptr, logBuffer.data());
        glDeleteShader(m_id);
        m_id = 0;
        throw std::runtime_error("Shader compilation failed for " + path.string() + ":\n" + std::string(logBuffer.data()));
    }
}

Shader::~Shader() {
    if (m_id != 0) {
        glDeleteShader(m_id);
    }
}

Shader::Shader(Shader&& other) noexcept : m_id(other.m_id) {
    other.m_id = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        if (m_id != 0) {
            glDeleteShader(m_id);
        }
        m_id = other.m_id;
        other.m_id = 0;
    }
    return *this;
}

GLuint Shader::id() const noexcept {
    return m_id;
}

}  // namespace aleph
