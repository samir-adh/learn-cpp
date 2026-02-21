#define CATCH_CONFIG_MAIN
#include "car_software.h"
#include "service_bus.h"
#include <catch2/catch_test_macros.hpp>
#include <exception>

// ================================================================================================
// MOCKS
struct MockServiceBus : IServiceBus {
  int published_commands{};
  BrakeCommand last_command{};
  SpeedUpdateCallback speed_update_callback{};
  CarDetectedCallback car_detected_callback{};

  void publish(const BrakeCommand &command) override {
    published_commands++;
    last_command = command;
  }

  void subscribe(const SpeedUpdateCallback &callback) override {
    speed_update_callback = callback;
  }

  void subscribe(const CarDetectedCallback &callback) override {
    car_detected_callback = callback;
  }
};

// ================================================================================================
// TESTS

TEST_CASE("AutoBrake") {

  MockServiceBus mock_service_bus{};
  AutoBrake auto_brake{mock_service_bus};
  SECTION("initial speed is 0") {
    REQUIRE(auto_brake.get_speed_mps() == 0L); //, "speed not equal 0");
  }

  SECTION("initial sensitivity is five") {
    REQUIRE(auto_brake.get_collision_threshold_s() == 5L);
  }

  SECTION("sensitvity is greater than one") {
    try {
      auto_brake.set_collision_threshold_s(0.5);
    } catch (std::exception &) {
      return;
    }
    REQUIRE(false);
  }

  SECTION("speed is saved") {
    mock_service_bus.speed_update_callback(SpeedUpdate{100L});
    REQUIRE(100L == auto_brake.get_speed_mps());
    mock_service_bus.speed_update_callback(SpeedUpdate{50L});
    REQUIRE(50L == auto_brake.get_speed_mps());
  }

  SECTION("alert when imminent") {
    auto_brake.set_collision_threshold_s(10L);
    mock_service_bus.speed_update_callback(SpeedUpdate{100L});
    mock_service_bus.car_detected_callback(CarDetected{100L, 0L});
    REQUIRE(mock_service_bus.published_commands == 1);
  }
}
