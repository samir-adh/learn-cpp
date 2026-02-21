/*
 * Create an UnsignedBigInteger class that can handle numbers bigger than a
 * long. You can use a byte array as the internal representation (for example,
 * uint8_t[] or char[]). Implement operator overloads for operator+ and
 * operator-. Perform runtime checks for overflow. For the intrepid, also
 * implement operator*, operator/, and operator%. Make sure that your operator
 * overloads work for both int types and UnsignedBigInteger types. Implement an
 * operator int type conversion. Perform a runtime check if narrowing would
 * occur.
 */

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <limits>
#include <new>
#include <stdexcept>

struct UnsignedBigInterger {
public:
  // We'll use big endian
  std::uint8_t repr[16];

  UnsignedBigInterger() {
    for (auto i = 0; i < 16; i++) {
      repr[i] = 0;
    }
  }

  UnsignedBigInterger(unsigned long value) {
    for (auto i = 0; i < 16; i++) {
      repr[i] = 0;
    }

    for (std::size_t i = 0; i < sizeof(unsigned long); i++) {
      auto byte_index = 15 - i;
      unsigned mask = (1 << 8) - 1;
      repr[byte_index] = value & mask;
      value = (value >> 8);
    }
  }

  void increase_at(std::uint8_t value, std::size_t at) {
    std::uint8_t new_value = repr[at] + value;
    auto carry_over = (new_value < repr[at]) || (new_value < value);
    repr[at] = new_value;
    at--;
    while (carry_over && at >= 0) {
      new_value = repr[at] + carry_over;
      carry_over = (new_value < repr[at]) || (new_value < value);
      repr[at] = new_value;
      at--;
    }
    if (carry_over) {
      throw std::overflow_error("Overflow !");
    }
  }

  UnsignedBigInterger operator+(unsigned long value) {
    auto new_value = *this;
    for (std::size_t i = 0; i < sizeof(unsigned long); i++) {
      auto byte_index = 15 - i;
      unsigned mask = (1 << 8) - 1;
      new_value.increase_at(value & mask, byte_index);
      value = (value >> 8);
    }
    return new_value;
  }

  UnsignedBigInterger operator+(UnsignedBigInterger other) {
    auto new_value = *this;
    for (std::size_t i = 0; i < 16; i++) {
      auto byte_index = 15 - i;
      new_value.increase_at(other.repr[byte_index], byte_index);
    }
    return new_value;
  }

  void decrease_at(std::uint8_t value, std::size_t at) {
    std::uint8_t new_value = repr[at] - value;
    auto carry_over = (new_value > repr[at]);
    repr[at] = new_value;
    at--;
    while (carry_over && at >= 0) {
      new_value = repr[at] - carry_over;
      carry_over = (new_value > repr[at]);
      repr[at] = new_value;
      at--;
    }
    if (carry_over) {
      throw std::overflow_error("Underflow !");
    }
  }

  UnsignedBigInterger operator-(unsigned long value) {
    auto new_value = *this;
    for (std::size_t i = 0; i < sizeof(unsigned long); i++) {
      auto byte_index = 15 - i;
      unsigned mask = (1 << 8) - 1;
      new_value.decrease_at(value & mask, byte_index);
      value = (value >> 8);
    }
    return new_value;
  }

  UnsignedBigInterger operator-(UnsignedBigInterger other) {
    auto new_value = *this;
    for (std::size_t i = 0; i < 16; i++) {
      auto byte_index = 15 - i;
      new_value.decrease_at(other.repr[byte_index], byte_index);
    }
    return new_value;
  }
  operator int() const {
    // Check that the value is less than 2^(4*8)
    for (size_t i = 0; i < 12; i++) {
      if (repr[i] != 0) {
        throw std::runtime_error("narrowing conversion!");
      }
    }
    int result = repr[12];
    for (size_t i = 1; i < 4; i++) {
      result = result << 8;
      auto byte_index = 12 + i;
      result += repr[byte_index];
    }
    return result;
  }

  void print() {
    for (auto i = 0; i < 16; i++) {
      std::cout << unsigned(repr[i]) << " ";
    }
  }
};

int main() {
  UnsignedBigInterger biggie{16777215};
  // UnsignedBigInterger tupac{1};
  // // biggie = biggie + 1;
  // biggie = tupac + biggie;
  
  for (auto i = 0; i < 16; i++) {
    std::cout << unsigned(biggie.repr[i]) << " ";
  }
  std::cout << std::endl;
  std::cout << int(biggie) << std::endl;
}
