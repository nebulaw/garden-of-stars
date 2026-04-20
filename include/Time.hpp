#pragma once

#include <chrono>
#include <cstdint>

class Time {
public:
  Time();

  void tick();
  void reset();

  void setTargetFPS(float fps);
  void setFixedMode(float fps);
  void unsetFixedMode();

  float deltaTime() const { return deltaTime_; }
  float elapsed() const { return elapsed_; }
  float fps() const { return fps_; }
  uint64_t frameCount() const { return frameCount_; }
  bool isFixedMode() const { return fixedMode_; }

private:
  using Clock = std::chrono::steady_clock;
  using TimePoint = std::chrono::time_point<Clock>;
  using Duration = Clock::duration;

  static constexpr float kMaxDeltaTime = 1.0f / 15.0f;
  static constexpr float kSpinThreshold = 0.001f;

  void capFrame();

  TimePoint startTime_;
  TimePoint lastTime_;

  float deltaTime_ = 0.0f;
  float elapsed_ = 0.0f;
  float fps_ = 0.0f;
  float fpsAcc_ = 0.0f;
  uint32_t fpsFrameCount_ = 0;

  uint64_t frameCount_ = 0;

  float targetFrameTime_ = 0.0f;
  bool fixedMode_ = false;
  float fixedDelta_ = 0.0f;
};
