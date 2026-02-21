#include "fibonacci.h"
#include "prime.h"
#include <iostream>
int main() {
    auto n = 1000;
    std::cout << "Fibonacci numbers : \n";
  for (auto i : FibonacciRange{n}) {
    std::cout << i << " ";
  }
  std::cout << "\n";
  std::cout << std::endl;
  std::cout << "Prime numbers : \n";
  for (auto j : PrimeRange{n}) {
    std::cout << j << " ";
  }
  std::cout << "\n";
}
