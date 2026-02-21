# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Default target
.PHONY: run clean

run:
	g++ -std=c++17 -Wall -Wextra statements.cpp fibonacci.cpp prime.cpp -o statements.out
	./statements.out

clean:
	rm -f *.o *.out