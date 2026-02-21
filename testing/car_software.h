#pragma once

#include "service_bus.h"
#include <stdexcept>

struct AutoBrake {
private:
  IServiceBus &bus;
  double speed_mps;
  double collision_threshold_s;

public:
  AutoBrake(IServiceBus &bus)
      : bus{bus}, speed_mps{0}, collision_threshold_s{5} {
    bus.subscribe(
        [this](const SpeedUpdate &update) { speed_mps = update.velocity_mps; });
    bus.subscribe([this, &bus](const CarDetected &update) {
      auto relative_velocity = speed_mps - update.velocity_mps;
      if (relative_velocity == 0) {
        return;
      }
      auto time_to_collision = update.distance_m / relative_velocity;
      if (time_to_collision > 0 && time_to_collision < collision_threshold_s) {
        bus.publish(BrakeCommand{time_to_collision});
      }
    });
  };

  void set_collision_threshold_s(double x) {
    if (x < 1) {
      throw std::runtime_error{"Collision threshold is less than 1."};
    }
    collision_threshold_s = x;
  }
  double get_collision_threshold_s() const { return collision_threshold_s; }
  double get_speed_mps() const { return speed_mps; }
};
