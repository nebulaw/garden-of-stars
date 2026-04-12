#pragma once

#include <filesystem>

#include <glad/glad.h>
#include <glm/glm.hpp>

namespace aleph {

class Program {
public:
    Program(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath);
    ~Program();

    Program(const Program&) = delete;
    Program& operator=(const Program&) = delete;
    Program(Program&& other) noexcept;
    Program& operator=(Program&& other) noexcept;

    void use() const noexcept;
    GLuint id() const noexcept;

    void setUniform(const char* name, int value) const;
    void setUniform(const char* name, float value) const;
    void setUniform(const char* name, float x, float y) const;
    void setUniform(const char* name, const glm::vec3& value) const;
    void setUniformMat3(const char* name, const glm::mat3& value) const;
    void setUniformMat4(const char* name, const glm::mat4& value) const;

private:
    GLint uniformLocation(const char* name) const;

    GLuint m_id = 0;
};

}  // namespace aleph
