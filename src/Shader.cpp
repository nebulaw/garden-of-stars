#include "Shader.hpp"

#include <cstddef>
#include <filesystem>
#include <glad/glad.h>
#include <glm/mat4x4.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace {
class ScopedShader {
public:
  explicit ScopedShader(unsigned int id) noexcept : id_(id) {}

  ~ScopedShader() {
    if (id_ != 0) {
      glDeleteShader(id_);
    }
  }

  ScopedShader(const ScopedShader &) = delete;
  ScopedShader &operator=(const ScopedShader &) = delete;

  ScopedShader(ScopedShader &&other) noexcept : id_(other.id_) {
    other.id_ = 0;
  }

  ScopedShader &operator=(ScopedShader &&other) noexcept {
    if (this != &other) {
      if (id_ != 0) {
        glDeleteShader(id_);
      }
      id_ = other.id_;
      other.id_ = 0;
    }
    return *this;
  }

  [[nodiscard]] unsigned int get() const noexcept { return id_; }

private:
  unsigned int id_ = 0;
};
} // namespace

Shader::Shader(const std::filesystem::path &vertexPath,
               const std::filesystem::path &fragmentPath)
    : vertexPath_(vertexPath), fragmentPath_(fragmentPath) {
  this->programId_ = buildProgram(vertexPath_, fragmentPath_);
}

Shader::~Shader() { destroy(); }

Shader::Shader(Shader &&other) noexcept
    : programId_(std::exchange(other.programId_, 0)),
      vertexPath_(std::move(other.vertexPath_)),
      fragmentPath_(std::move(other.fragmentPath_)) {}

Shader &Shader::operator=(Shader &&other) noexcept {
  if (this != &other) {
    destroy();
    programId_ = std::exchange(other.programId_, 0);
    vertexPath_ = std::move(other.vertexPath_);
    fragmentPath_ = std::move(other.fragmentPath_);
  }
  return *this;
}

void Shader::use() const { glUseProgram(programId_); }

void Shader::reload() {
  const unsigned int newProgram = buildProgram(vertexPath_, fragmentPath_);
  destroy();
  programId_ = newProgram;
}

unsigned int Shader::id() const noexcept { return programId_; }

void Shader::setBool(std::string_view name, bool value) const {
  glUniform1i(getUniformLocation(programId_, name), static_cast<int>(value));
}
void Shader::setInt(std::string_view name, int value) const {
  glUniform1i(getUniformLocation(programId_, name), value);
}
void Shader::setFloat(std::string_view name, float value) const {
  glUniform1f(getUniformLocation(programId_, name), value);
}
void Shader::setVec2(std::string_view name, const glm::vec2 &value) const {
  glUniform2fv(getUniformLocation(programId_, name), 1, glm::value_ptr(value));
}
void Shader::setVec3(std::string_view name, const glm::vec3 &value) const {
  glUniform3fv(getUniformLocation(programId_, name), 1, glm::value_ptr(value));
}
void Shader::setVec4(std::string_view name, const glm::vec4 &value) const {
  glUniform4fv(getUniformLocation(programId_, name), 1, glm::value_ptr(value));
}
void Shader::setMat4(std::string_view name, const glm::mat4 &value) const {
  glUniformMatrix4fv(getUniformLocation(programId_, name), 1, GL_FALSE,
                     glm::value_ptr(value));
}

unsigned int Shader::buildProgram(const std::filesystem::path &vertexPath,
                                  const std::filesystem::path &fragmentPath) {
  const std::string vertexSource = readFile(vertexPath);
  const std::string fragmentSource = readFile(fragmentPath);

  const ScopedShader vertexShader(
      compileShader(GL_VERTEX_SHADER, vertexSource, vertexPath.string()));
  const ScopedShader fragmentShader(
      compileShader(GL_FRAGMENT_SHADER, fragmentSource, fragmentPath.string()));

  const unsigned int program = glCreateProgram();
  glAttachShader(program, vertexShader.get());
  glAttachShader(program, fragmentShader.get());
  glLinkProgram(program);

  int success = 0;
  glGetProgramiv(program, GL_LINK_STATUS, &success);
  if (success == 0) {
    int logLength = 0;
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);

    std::string infoLog(static_cast<std::size_t>(logLength), '\0');
    glGetProgramInfoLog(program, logLength, nullptr, infoLog.data());

    glDeleteProgram(program);
    throw std::runtime_error("Shader link failed:\n" + infoLog);
  }

  return program;
}

std::string Shader::readFile(const std::filesystem::path &path) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("Failed to open shader file: " + path.string());
  }

  file.seekg(0, std::ios::end);
  const std::streamsize size = file.tellg();
  file.seekg(0, std::ios::beg);

  std::string contents(static_cast<std::size_t>(size), '\0');
  if (!file.read(contents.data(), size)) {
    throw std::runtime_error("Failed to read shader file: " + path.string());
  }

  return contents;
}

unsigned int Shader::compileShader(unsigned int shaderType,
                                   const std::string &source,
                                   const std::string &debugName) {
  const unsigned int shader = glCreateShader(shaderType);
  const char *sourcePtr = source.c_str();

  glShaderSource(shader, 1, &sourcePtr, nullptr);
  glCompileShader(shader);

  int success = 0;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (success == 0) {
    int logLength = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
    std::string infoLog(static_cast<std::size_t>(logLength), '\0');
    glGetShaderInfoLog(shader, logLength, nullptr, infoLog.data());
    glDeleteShader(shader);
    throw std::runtime_error("Shader compile failed for " + debugName + ":\n" +
                             infoLog);
  }

  return shader;
}

int Shader::getUniformLocation(unsigned int programId, std::string_view name) {
  const std::string uniformName(name);
  const int location = glGetUniformLocation(programId, uniformName.c_str());

  if (location == -1) {
    throw std::runtime_error("Uniform not found: " + uniformName);
  }

  return location;
}

void Shader::destroy() noexcept {
  if (programId_ != 0) {
    glDeleteProgram(programId_);
    programId_ = 0;
  }
}
