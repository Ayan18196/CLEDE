# CLEDE - Campus Logistics and Emergency Dispatch Engine

## Project Information

**Course:** CSCI 2304 - Data Structures and Algorithms  
**Programming Language:** C++17

**Team Members:**
- Ayan Isgandarova - 18196
- Nuran Bayramov - 20546

## 1. Project Description

CLEDE is a console-based application developed for the Data Structures and Algorithms course.

The program manages campus deliveries, emergency requests, vehicles, packages, and roads.

Different data structures are used to manage the information. Dijkstra's algorithm is used to calculate the shortest paths, and emergency requests are prioritized over routine requests.

## 2. Data Structures and Algorithms

### Binary Search Tree (BST)

A Binary Search Tree is used to store packages.

It supports inserting, searching, and deleting packages, as well as finding their destinations.

### Singly Linked List

A singly linked list is used to manage vehicles.

It supports adding, removing, and searching for vehicles. Vehicle status is also updated when a request is assigned or completed.

### FIFO Queue

A custom FIFO queue stores routine requests.

Requests are processed in the order they arrive.

### Max Heap

A binary max heap stores emergency requests.

Requests with higher urgency are given higher priority.

### Graph and Dijkstra

An undirected weighted graph represents the campus road network.

Dijkstra's algorithm finds the shortest route between two locations.

### Dispatcher

The dispatcher handles requests and assigns available vehicles based on priority, vehicle capabilities, and shortest routes.

### Audit Log

A doubly linked list is used to record commands and their results.

## 3. Bonus Features

### B-2: Dynamic Road Closures

**Implemented by:** Ayan Isgandarova

This feature allows roads to be temporarily closed and reopened.

**Commands:**
- `CLOSE_EDGE A B`
- `OPEN_EDGE A B`

Closed roads are excluded from shortest-path calculations. When a road is reopened, it can be used again.

**Example:**

| Operation | Shortest Route | Cost |
|---|---|---|
| Initial route | A-B-C-D | 7 |
| Close B-C | A-B-D | 9 |
| Close B-D | A-C-D | 10 |
| Close A-C | Unreachable | - |
| Open B-C | A-B-C-D | 7 |

Separate tests are included for road closures and alternative routes.

### B-4: Greedy Service Windows

**Implemented by:** Nuran Bayramov

This bonus uses a greedy algorithm to select the maximum number of non-overlapping service windows for vehicles.

**Commands:**
- `ADD_WINDOW`
- `SHOW_WINDOWS`
- `PLAN_WINDOWS`
- `CLEAR_WINDOWS`

**Example:**

Vehicle V1 has six service windows:

- W1 [1,4)
- W2 [3,6)
- W3 [0,10)
- W4 [4,7)
- W5 [6,9)
- W6 [7,11)

The greedy algorithm selects three non-overlapping windows:

- W1 [1,4)
- W4 [4,7)
- W6 [7,11)

Result: V1 selected 3 of 6 windows.

Vehicle V2 has one window, X1 [0,20).

Result: V2 selected 1 of 1 windows.

The demo also checks invalid time intervals, duplicate window IDs,
negative values, unknown vehicles, and clearing all windows.

**Run B-4 Demo (PowerShell):**

`Get-Content samples/bonus_b4_demo.txt | .\clede.exe`

**Expected Output:**

`PLAN_WINDOWS OK: V1: selected 3 of 6 windows`

`PLAN_WINDOWS OK: V2: selected 1 of 1 windows`

`CLEAR_WINDOWS OK: cleared all windows`

## 4. Team Contributions

### Ayan Isgandarova

- Package BST
- Vehicle Linked List
- Campus Graph
- Dijkstra's shortest path algorithm
- Unit tests for assigned modules
- Bonus B-2: Dynamic Road Closures
- B-2 tests and demo

### Nuran Bayramov

- Routine Queue
- Emergency Max Heap
- Dispatcher
- Audit Log
- Command-line interface
- Integration tests
- Bonus B-4: Greedy Service Windows
- B-4 tests and demo
- Makefile

Project integration and final testing were handled jointly.

## 5. Compilation

**Requirements:**
- C++17
- g++ compiler

Open the terminal in the CLEDE project folder.

**Compile the program:**

`g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o clede.exe`

**Run the program:**

`.\clede.exe`

## 6. Running Sample Scenarios

Sample command files are included in the `samples` folder.

**Main reference scenario:**

`Get-Content samples/reference_scenario.txt | .\clede.exe`

**Bonus B-2 demo:**

`Get-Content samples/bonus_b2_demo.txt | .\clede.exe`

**Bonus B-4 demo:**

`Get-Content samples/bonus_b4_demo.txt | .\clede.exe`

These commands are intended for Windows PowerShell.

## 7. Testing

Unit tests and integration tests are included in the `tests` folder.

### Main Integration Tests

**Compile:**

`g++ -std=c++17 -Wall -Wextra -pedantic tests/run_tests.cpp src/package_bst.cpp src/vehicle_list.cpp src/campus_graph.cpp src/routine_queue.cpp src/emergency_heap.cpp src/audit_log.cpp src/dispatcher.cpp src/service_windows.cpp -o run_tests.exe`

**Run:**

`.\run_tests.exe`

### Bonus B-2: Dynamic Road Closures

Compile:
```powershell
g++ -std=c++17 tests/test_road_closures.cpp src/campus_graph.cpp -o test_b2.exe
```

Run:
```powershell
.\test_b2.exe
```

Tests cover closing and reopening roads, alternative routes, unreachable destinations, and invalid operations.

### Bonus B-4: Greedy Service Windows

Compile:
```powershell
g++ -std=c++17 tests/test_service_windows.cpp src/service_windows.cpp -o test_b4.exe
```

Run:
```powershell
.\test_b4.exe
```

Tests cover non-overlapping windows, greedy selection, invalid intervals, duplicate IDs, and multiple vehicles.

## 8. Project Structure

**src/**

Contains the source code and header files for the data structures, algorithms, dispatcher, bonus features, and main program.

**tests/**

Contains unit tests and integration tests.

**samples/**

Contains example command files:
- `reference_scenario.txt`
- `bonus_b2_demo.txt`
- `bonus_b4_demo.txt`

**Makefile**

Contains build and test instructions.

**README.md**

Contains project information and instructions.

## 9. Conclusion

CLEDE demonstrates the use of data structures and algorithms in a campus logistics and emergency dispatch system.

The project includes custom implementations of BSTs, linked lists, queues, heaps, graphs, Dijkstra's algorithm, and greedy scheduling, along with testing and two bonus features.