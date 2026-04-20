#include "Time.hpp"

#include <chrono>
#include <thread>

Time::Time() : startTime_(Clock::now()), lastTime_(Clock::now()) {}

void Time::tick() {
  capFrame();

  const TimePoint now = Clock::now();
  using Seconds = std::chrono::duration<float>;

  if (fixedMode_) {
    deltaTime_ = fixedDelta_;
    elapsed_ += fixedDelta_;
  } else {
    float raw = std::chrono::duration_cast<Seconds>(now - lastTime_).count();
    deltaTime_ = (raw < kMaxDeltaTime) ? raw : kMaxDeltaTime;
    elapsed_ = std::chrono::duration_cast<Seconds>(now - startTime_).count();
  }

  lastTime_ = now;
  frameCount_++;

  fpsAcc_ += deltaTime_;
  fpsFrameCount_++;
  if (fpsAcc_ >= 0.5f) {
    fps_ = static_cast<float>(fpsFrameCount_) / fpsAcc_;
    fpsAcc_ = 0.0f;
    fpsFrameCount_ = 0;
  }
}

void Time::reset() {
  startTime_ = Clock::now();
  lastTime_ = Clock::now();
  elapsed_ = 0.0f;
  frameCount_ = 0;
  fps_ = 0.0f;
  fpsAcc_ = 0.0f;
  fpsFrameCount_ = 0;
}

void Time::setTargetFPS(float fps) {
  targetFrameTime_ = (fps > 0.0f) ? (1.0f / fps) : 0.0f;
}

void Time::setFixedMode(float fps) {
  fixedMode_ = true;
  fixedDelta_ = 1.0f / fps;
  targetFrameTime_ = fixedDelta_;
}

void Time::unsetFixedMode() {
  fixedMode_ = false;
  fixedDelta_ = 0.0f;
}

void Time::capFrame() {
  if (targetFrameTime_ <= 0.0f) {
    return;
  }

  using Seconds = std::chrono::duration<float>;

  const auto frameTarget = lastTime_ + std::chrono::duration_cast<Duration>(
                                           Seconds(targetFrameTime_));
  const auto spinStart = frameTarget - std::chrono::duration_cast<Duration>(
                                           Seconds(kSpinThreshold));

  std::this_thread::sleep_until(spinStart);
  while (Clock::now() < frameTarget) {
  }
}
