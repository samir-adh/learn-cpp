# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -lCatch2Main -lCatch2

# Default target
.PHONY: run clean test

run: car_software.h main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o main.out
	./main.out
	rm ./main.out

test: car_software.h tests.cpp
	$(CXX) $(CXXFLAGS) tests.cpp -o tests.out 
	./tests.out
	rm ./tests.out

catch: tests_catch.cpp
	$(CXX) $(CXXFLAGS) tests_catch.cpp -o tests_catch.out 	
	./tests_catch.out
	rm ./tests_catch.out

clean:
	rm -f *.o *.out