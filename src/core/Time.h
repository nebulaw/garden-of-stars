#pragma once

namespace aleph {

class Time {
public:
    static void tick();
    static double elapsedSeconds();
    static double deltaSeconds();

private:
    static double s_elapsedSeconds;
    static double s_deltaSeconds;
    static double s_lastTickSeconds;
};

}  // namespace aleph
