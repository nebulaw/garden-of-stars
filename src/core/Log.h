#pragma once

#include <string_view>

namespace aleph::log {

void info(std::string_view message);
void warn(std::string_view message);
void error(std::string_view message);

}  // namespace aleph::log
