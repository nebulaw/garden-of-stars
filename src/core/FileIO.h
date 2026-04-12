#pragma once

#include <filesystem>
#include <string>
#include <unordered_set>

namespace aleph::fileio {

std::string readTextFile(const std::filesystem::path& path);
std::string preprocessShaderSource(const std::filesystem::path& path);

}  // namespace aleph::fileio
