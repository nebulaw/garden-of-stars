#include "Time.hpp"

#include <chrono>

Time::Time() : startTime_(Clock::now()), lastTime_(Clock::now()) {}

void Time::tick() {
  const TimePoint now = Clock::now();
  using Seconds = std::chrono::duration<float>;

  float raw = std::chrono::duration_cast<Seconds>(now - lastTime_).count();
  deltaTime_ = (raw < kMaxDeltaTime) ? raw : kMaxDeltaTime;
  elapsed_ = std::chrono::duration_cast<Seconds>(now - startTime_).count();
  lastTime_ = now;
  frameCount_++;
}

void Time::reset() {
  startTime_ = Clock::now();
  lastTime_ = Clock::now();
  elapsed_ = 0.0f;
  frameCount_ = 0;
}
