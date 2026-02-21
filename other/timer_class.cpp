#include <string>
#include <sys/time.h>

#include <chrono>
#include <ctime>
#include <iostream>
#include <utility>

static int timer_id_counter = 0;

std::time_t get_current_time_ms() {
  struct timeval time_now{};
  gettimeofday(&time_now, nullptr);
  time_t time_msecs = (time_now.tv_sec * 1000) + (time_now.tv_usec / 1000);
  return time_msecs;
}

struct TimerClass {
private:
  std::time_t timestamp;
  int timer_id;

public:
  TimerClass() : timer_id{++timer_id_counter} {
    timestamp = get_current_time_ms();
  }

  ~TimerClass() {
    if (timestamp > 0) {
      auto end_time = get_current_time_ms() - timestamp;
      std::cout << "timer " << timer_id << " lasted " << end_time << "ms.\n";
    }
  }

  TimerClass(const TimerClass &other)
      : timestamp{other.timestamp}, timer_id{++timer_id_counter} {

    std::cout << "copying timer " << other.timer_id << " to " << timer_id
              << "\n";
  }

  TimerClass &operator=(const TimerClass &other) {
    std::cout << "copying timer " << other.timer_id << " to " << timer_id
              << "\n";
    this->timer_id = ++timer_id_counter;
    this->timestamp = other.timestamp;
    return *this;
  }

  TimerClass(TimerClass &&other)
      : timestamp{other.timestamp}, timer_id{++timer_id_counter} {

    std::cout << "moving timer " << other.timer_id << " to " << timer_id
              << "\n";
    other.timestamp = -1;
  }

  TimerClass &operator=(TimerClass &&other) {

    std::cout << "moving timer " << other.timer_id << " to " << timer_id
              << "\n";
    this->timer_id = ++timer_id_counter;
    this->timestamp = other.timestamp;
    other.timestamp = -1;
    return *this;
  }
};

// int main() {
//   TimerClass timer{};
//   for (auto i = 0; i < 10000000; i++) {
//     continue;
//   }
//   auto timer_constructed_copy{timer};
//   auto timer_assigned_copy = timer;

//   auto timer_constructed_move{std::move(timer)};
//   TimerClass timer2{};
//   auto timer_assigned_move = std::move(timer2);

//   std::cout << "hello" << std::endl;
// }