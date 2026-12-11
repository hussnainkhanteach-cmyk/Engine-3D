CXX := c++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude
LDLIBS := -lX11

.PHONY: all run test clean

all: bin/engine3d bin/test_engine

bin:
	mkdir -p bin

bin/engine3d: bin src/main.cpp src/engine.cpp include/engine/engine.hpp
	$(CXX) $(CXXFLAGS) src/main.cpp src/engine.cpp -o $@ $(LDLIBS)

bin/test_engine: bin tests/test_engine.cpp src/engine.cpp include/engine/engine.hpp
	$(CXX) $(CXXFLAGS) tests/test_engine.cpp src/engine.cpp -o $@ $(LDLIBS)

test: bin/test_engine
	./bin/test_engine

run: bin/engine3d
	./bin/engine3d

clean:
	rm -rf bin
