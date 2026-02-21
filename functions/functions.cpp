#include <iostream>
auto add_one(int value) {
  return value + 1;
  // return value;
}

int main() {
  auto a = 0;
  int (*operation)(int) = add_one;
  operation(a);
  std::cout << "value of a:" << &operation << std::endl;
}
