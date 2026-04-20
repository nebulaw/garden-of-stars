#pragma once

#include <chrono>
#include <cstdint>

class Time {
public:
  Time();

  void tick();
  void reset();

  float deltaTime() const { return deltaTime_; }
  float elapsed() const { return elapsed_; }
  uint64_t frameCount() const { return frameCount_; }

private:
  using Clock = std::chrono::steady_clock;
  using TimePoint = std::chrono::time_point<Clock>;

  static constexpr float kMaxDeltaTime = 1.0f / 15.0f;

  TimePoint startTime_;
  TimePoint lastTime_;

  float deltaTime_ = 0.0f;
  float elapsed_ = 0.0f;
  uint64_t frameCount_ = 0;
};
