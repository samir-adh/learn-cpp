#include <cstdio>
bool is_prime(int value) {
  for (auto i = 2; i < value; i++) {
    if (value % i == 0) {
      return false;
    }
  }
  return true;
}

int main() {
  auto current = 2;
  auto next_val = current+1;
  while (!is_prime(next_val)) {
    next_val += 1;
  }
  printf("%d\n", next_val);
}
