#include "graphics/Program.h"

#include <stdexcept>
#include <vector>

#include <glm/gtc/type_ptr.hpp>

#include "graphics/Shader.h"

namespace aleph {

Program::Program(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath) {
    Shader vertexShader(GL_VERTEX_SHADER, vertexPath);
    Shader fragmentShader(GL_FRAGMENT_SHADER, fragmentPath);

    m_id = glCreateProgram();
    glAttachShader(m_id, vertexShader.id());
    glAttachShader(m_id, fragmentShader.id());
    glLinkProgram(m_id);

    GLint success = GL_FALSE;
    glGetProgramiv(m_id, GL_LINK_STATUS, &success);
    if (success == GL_FALSE) {
        GLint logLength = 0;
        glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &logLength);
        std::vector<char> logBuffer(static_cast<std::size_t>(logLength), '\0');
        glGetProgramInfoLog(m_id, logLength, nullptr, logBuffer.data());
        glDeleteProgram(m_id);
        m_id = 0;
        throw std::runtime_error(
            "Program link failed for " + vertexPath.string() + " and " + fragmentPath.string() + ":\n" +
            std::string(logBuffer.data()));
    }
}

Program::~Program() {
    if (m_id != 0) {
        glDeleteProgram(m_id);
    }
}

Program::Program(Program&& other) noexcept : m_id(other.m_id) {
    other.m_id = 0;
}

Program& Program::operator=(Program&& other) noexcept {
    if (this != &other) {
        if (m_id != 0) {
            glDeleteProgram(m_id);
        }
        m_id = other.m_id;
        other.m_id = 0;
    }
    return *this;
}

void Program::use() const noexcept {
    glUseProgram(m_id);
}

GLuint Program::id() const noexcept {
    return m_id;
}

void Program::setUniform(const char* name, int value) const {
    glUniform1i(uniformLocation(name), value);
}

void Program::setUniform(const char* name, float value) const {
    glUniform1f(uniformLocation(name), value);
}

void Program::setUniform(const char* name, float x, float y) const {
    glUniform2f(uniformLocation(name), x, y);
}

void Program::setUniform(const char* name, const glm::vec3& value) const {
    glUniform3fv(uniformLocation(name), 1, glm::value_ptr(value));
}

void Program::setUniformMat3(const char* name, const glm::mat3& value) const {
    glUniformMatrix3fv(uniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

void Program::setUniformMat4(const char* name, const glm::mat4& value) const {
    glUniformMatrix4fv(uniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

GLint Program::uniformLocation(const char* name) const {
    return glGetUniformLocation(m_id, name);
}

}  // namespace aleph
