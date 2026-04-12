#include "core/Time.h"

#include <GLFW/glfw3.h>

namespace aleph {

double Time::s_elapsedSeconds = 0.0;
double Time::s_deltaSeconds = 0.0;
double Time::s_lastTickSeconds = 0.0;

void Time::tick() {
    const double now = glfwGetTime();
    s_deltaSeconds = now - s_lastTickSeconds;
    s_elapsedSeconds = now;
    s_lastTickSeconds = now;
}

double Time::elapsedSeconds() {
    return s_elapsedSeconds;
}

double Time::deltaSeconds() {
    return s_deltaSeconds;
}

}  // namespace aleph
