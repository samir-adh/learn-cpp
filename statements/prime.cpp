#include "prime.h"

bool PrimeIterator::operator!=(int x) const { return x >= current; }

PrimeIterator &PrimeIterator::operator++() {
  auto next_value = current+1;
  while (!is_prime(next_value)) {
    next_value++;
  }
  current = next_value;
  return *this;
}

int PrimeIterator::operator*() {
    return current;
}

bool is_prime(int value) {
  for (auto i = 2; i < value; i++) {
    if (value % i == 0) {
      return false;
    }
  }
  return true;
}

PrimeRange::PrimeRange(int max) : max{max} {};
PrimeIterator PrimeRange::begin() const { return PrimeIterator{}; }
int PrimeRange::end() const { return max; }
