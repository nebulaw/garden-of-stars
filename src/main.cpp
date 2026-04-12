#include <exception>

#include "app/Application.h"
#include "core/Log.h"

int main() {
    try {
        aleph::Application app;
        app.run();
    } catch (const std::exception& exception) {
        aleph::log::error(exception.what());
        return 1;
    }

    return 0;
}
