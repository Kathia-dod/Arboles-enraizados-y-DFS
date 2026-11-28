CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude

CORE_SRCS = src/Graph.cpp src/DFS.cpp src/EulerTour.cpp

all: tree_app

tree_app: $(CORE_SRCS) src/main.cpp
	$(CXX) $(CXXFLAGS) $(CORE_SRCS) src/main.cpp -o tree_app

test: $(CORE_SRCS) tests/test.cpp
	$(CXX) $(CXXFLAGS) $(CORE_SRCS) tests/test.cpp -o run_tests
	./run_tests

bench: $(CORE_SRCS) experiments/benchmark.cpp
	$(CXX) $(CXXFLAGS) -DNDEBUG $(CORE_SRCS) experiments/benchmark.cpp -o benchmark
	./benchmark

clean:
	rm -f tree_app run_tests benchmark
