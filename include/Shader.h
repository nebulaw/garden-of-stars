#ifndef SHADER_H
#define SHADER_H

#include <filesystem>
#include <string>
#include <string_view>

#include <glm/mat4x4.hpp>

class Shader {
public:
  Shader(const std::filesystem::path &vertexPath,
         const std::filesystem::path &fragmentPath);
  ~Shader();

  Shader(const Shader &) = delete;
  Shader &operator=(const Shader &) = delete;

  Shader(Shader &&other) noexcept;
  Shader &operator=(Shader &&other) noexcept;

  void use() const;
  void reload();

  [[nodiscard]] unsigned int id() const noexcept;

  void setBool(std::string_view name, bool value) const;
  void setInt(std::string_view name, int value) const;
  void setFloat(std::string_view name, float value) const;
  void setVec2(std::string_view name, const glm::vec2 &value) const;
  void setVec3(std::string_view name, const glm::vec3 &value) const;
  void setVec4(std::string_view name, const glm::vec4 &value) const;
  void setMat4(std::string_view name, const glm::mat4 &value) const;

private:
  unsigned int programId_ = 0;
  std::filesystem::path vertexPath_;
  std::filesystem::path fragmentPath_;

  [[nodiscard]] static unsigned int
  buildProgram(const std::filesystem::path &vertexPath,
               const std::filesystem::path &fragmentPath);

  [[nodiscard]] static std::string readFile(const std::filesystem::path &path);

  [[nodiscard]] static unsigned int compileShader(unsigned int shaderType,
                                                  const std::string &source,
                                                  const std::string &debugName);

  [[nodiscard]] static int getUniformLocation(unsigned int programId,
                                              std::string_view name);

  void destroy() noexcept;
};

#endif // SHADER_H
