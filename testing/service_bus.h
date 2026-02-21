#pragma once

#include <functional>

struct CarDetected {
  double distance_m;
  double velocity_mps;
};

struct SpeedUpdate {
  double velocity_mps;
};
struct BrakeCommand {
  double time_to_collision_s;
};

using SpeedUpdateCallback = std::function<void(const SpeedUpdate &)>;
using CarDetectedCallback = std::function<void(const CarDetected &)>;

struct IServiceBus {
  virtual ~IServiceBus() = default;
  virtual void publish(const BrakeCommand &) = 0;
  virtual void subscribe(const SpeedUpdateCallback &) = 0;
  virtual void subscribe(const CarDetectedCallback &) = 0;
};
