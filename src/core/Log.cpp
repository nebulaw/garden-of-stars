#include "core/Log.h"

#include <iostream>

namespace aleph::log {

namespace {

void write(std::string_view level, std::string_view message, std::ostream& stream) {
    stream << "[ALEPH][" << level << "] " << message << '\n';
}

}  // namespace

void info(std::string_view message) {
    write("INFO", message, std::cout);
}

void warn(std::string_view message) {
    write("WARN", message, std::cout);
}

void error(std::string_view message) {
    write("ERROR", message, std::cerr);
}

}  // namespace aleph::log
