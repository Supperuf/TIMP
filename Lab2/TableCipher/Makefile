CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
CPPFLAGS ?=
.PHONY: all clean
all: build/cipher

build/cipher: $(wildcard src/*.cpp) $(wildcard src/*.h)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(wildcard src/*.cpp) -o $@

clean:
	rm -rf build
