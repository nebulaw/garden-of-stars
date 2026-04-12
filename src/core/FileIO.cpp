#include "core/FileIO.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace aleph::fileio {

namespace {

std::string preprocessShaderSourceImpl(const std::filesystem::path& path, std::unordered_set<std::string>& includeStack) {
    const auto canonical = std::filesystem::weakly_canonical(path);
    const std::string key = canonical.string();
    if (!includeStack.insert(key).second) {
        throw std::runtime_error("Cyclic shader include detected at: " + key);
    }

    std::ifstream file(canonical);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + key);
    }

    std::ostringstream output;
    std::string line;
    while (std::getline(file, line)) {
        if (line.rfind("#include \"", 0) == 0) {
            const auto closingQuote = line.find('"', 10);
            if (closingQuote == std::string::npos) {
                throw std::runtime_error("Malformed include directive in: " + key);
            }

            const auto includeName = line.substr(10, closingQuote - 10);
            const auto includePath = canonical.parent_path() / includeName;
            output << preprocessShaderSourceImpl(includePath, includeStack);
            continue;
        }

        output << line << '\n';
    }

    includeStack.erase(key);
    return output.str();
}

}  // namespace

std::string readTextFile(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + path.string());
    }

    std::ostringstream contents;
    contents << file.rdbuf();
    return contents.str();
}

std::string preprocessShaderSource(const std::filesystem::path& path) {
    std::unordered_set<std::string> includeStack;
    return preprocessShaderSourceImpl(path, includeStack);
}

}  // namespace aleph::fileio
