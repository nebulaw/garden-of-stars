#include "Application.hpp"

#include <cstdio>
#include <exception>

int main() {
  try {
    Application app;
    return app.run();
  } catch (const std::exception &ex) {
    std::fprintf(stderr, "%s\n", ex.what());
    return 1;
  }
}
