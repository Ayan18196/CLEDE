# CLEDE Makefile. Uses the exact build commands from the project contract.

CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic

ifeq ($(OS),Windows_NT)
	EXE := .exe
	RM := del /Q 2>NUL || true
else
	EXE :=
	RM := rm -f
endif

# Sources the test runner needs (everything except main.cpp)
TEST_SRCS := src/package_bst.cpp src/vehicle_list.cpp src/campus_graph.cpp \
	src/routine_queue.cpp src/emergency_heap.cpp src/audit_log.cpp \
	src/dispatcher.cpp

ALL_SRCS := $(wildcard src/*.cpp)
HEADERS := $(wildcard src/*.hpp)

CLEDE_BIN := clede$(EXE)
TESTS_BIN := run_tests$(EXE)
BONUS_BIN := test_service_windows$(EXE)

.PHONY: all test test-bonus check demo bonus-demo clean

all: $(CLEDE_BIN)

$(CLEDE_BIN): $(ALL_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) src/*.cpp -o $(CLEDE_BIN)

$(TESTS_BIN): tests/run_tests.cpp $(TEST_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/run_tests.cpp $(TEST_SRCS) -o $(TESTS_BIN)

$(BONUS_BIN): tests/test_service_windows.cpp src/service_windows.cpp src/service_windows.hpp
	$(CXX) $(CXXFLAGS) tests/test_service_windows.cpp src/service_windows.cpp -o $(BONUS_BIN)

# make test -> build and run the main test runner
test: $(TESTS_BIN)
	./$(TESTS_BIN)

# make test-bonus -> build and run the bonus B-4 tests
test-bonus: $(BONUS_BIN)
	./$(BONUS_BIN)

# make check -> build the program and run every test
check: $(CLEDE_BIN) test test-bonus

# make demo -> run the reference scenario from the brief
demo: $(CLEDE_BIN)
	./$(CLEDE_BIN) < samples/reference_scenario.txt

# make bonus-demo -> run the bonus B-4 demo
bonus-demo: $(CLEDE_BIN)
	./$(CLEDE_BIN) < samples/bonus_b4_demo.txt

clean:
	$(RM) $(CLEDE_BIN) $(TESTS_BIN) $(BONUS_BIN)