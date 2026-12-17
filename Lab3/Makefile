CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
CPPFLAGS ?=
UNITTEST_CFLAGS ?=
UNITTEST_LIBS ?= -lUnitTest++
SOURCES := $(wildcard src/*.cpp) $(wildcard tests/*.cpp)
HEADERS := $(wildcard src/*.h) $(wildcard tests/*.h)
.PHONY: all test test-unittest clean
all: build/tests
build/tests: $(SOURCES) $(HEADERS)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -Isrc $(SOURCES) -o $@
build/tests-unittest: $(SOURCES) $(HEADERS)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(UNITTEST_CFLAGS) -Isrc \
	    -DUSE_UNITTESTPP $(SOURCES) -o $@ $(UNITTEST_LIBS)
test: build/tests
	./build/tests
test-unittest: build/tests-unittest
	./build/tests-unittest
clean:
	rm -rf build
