#include <iostream>

struct FibonacciIterator {
  int current{1};
  int last{1};
  bool operator!=(int) const;
  FibonacciIterator &operator++();

  int operator*() const { return current; }
};

struct FibonacciRange {
  const int max;
  explicit FibonacciRange(int max);
  FibonacciIterator begin() const;
int end() const;
};
