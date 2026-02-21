# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Default target
.PHONY: run clean

run:
	@if [ -z "$(FILE)" ]; then \
		echo "Usage: make run FILE=<filename>.cpp"; \
		exit 1; \
	fi
	$(CXX) $(CXXFLAGS) $(FILE) -o $(basename $(FILE)).out
	./$(basename $(FILE)).out

clean:
	rm -f *.o *.out