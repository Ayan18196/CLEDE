# CLEDE Makefile. Uses the exact build commands from the project contract.
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

# Sources the test runner needs (everything except main.cpp)
TEST_SRCS = src/package_bst.cpp src/vehicle_list.cpp src/campus_graph.cpp \
            src/routine_queue.cpp src/emergency_heap.cpp src/audit_log.cpp \
            src/dispatcher.cpp

ALL_SRCS = $(wildcard src/*.cpp)
HEADERS  = $(wildcard src/*.hpp)

.PHONY: all test check demo clean

all: clede

clede: $(ALL_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) src/*.cpp -o clede

run_tests: tests/run_tests.cpp $(TEST_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/run_tests.cpp $(TEST_SRCS) -o run_tests

# make test   -> build and run the main test runner
test: run_tests
	./run_tests

# make check  -> build the program and run the test suite
check: clede test

# make demo   -> run the reference scenario from the brief
demo: clede
	./clede < samples/reference_scenario.txt

clean:
	rm -f clede run_tests