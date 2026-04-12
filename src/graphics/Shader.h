#pragma once

#include <filesystem>
#include <string>

#include <glad/glad.h>

namespace aleph {

class Shader {
public:
    Shader(GLenum stage, const std::filesystem::path& path);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    GLuint id() const noexcept;

private:
    GLuint m_id = 0;
};

}  // namespace aleph
