# CLEDE - Campus Logistics and Emergency Dispatch Engine

## Project Information

**Course:** CSCI 2304 - Data Structures and Algorithms  
**Programming Language:** C++17

**Team Members:**
- Ayan Isgandarova - 18196
- Nuran Bayramov - 20546

## 1. Project Description

CLEDE is a console application for managing package deliveries and emergency requests on a campus. It keeps track of packages, vehicles, requests, and roads.

The project uses custom data structures for storing and processing information. Dijkstra's algorithm finds the shortest routes, and emergency requests are handled before routine requests.

## 2. Data Structures and Algorithms

| Module | Purpose |
|---|---|
| Package BST | Stores packages and supports insertion, search, and deletion. |
| Vehicle Linked List | Stores vehicles and manages their availability and location. |
| Routine FIFO Queue | Processes routine requests in arrival order. |
| Emergency Max Heap | Prioritizes emergency requests by urgency. |
| Campus Graph and Dijkstra | Represents roads and finds shortest routes. |
| Dispatcher | Assigns suitable available vehicles to requests. |
| Audit Log (Doubly Linked List) | Records commands and their results. |

## 3. Bonus Features

### B-2: Dynamic Road Closures

**Implemented by:** Ayan Isgandarova

**Description:** Roads can be closed and reopened. Dijkstra's algorithm ignores closed roads and calculates another route when possible.

**Commands:**
- `CLOSE_EDGE A B` - Closes the road between A and B.
- `OPEN_EDGE A B` - Reopens the road between A and B.

**Example:**

| Operation | Result | Cost |
|---|---|---|
| Initial route | A-B-C-D | 7 |
| Close B-C | A-B-D | 9 |
| Close B-D | A-C-D | 10 |
| Close A-C | UNREACHABLE | - |
| Open B-C | A-B-C-D | 7 |

**Demo (PowerShell):**

```powershell
Get-Content samples/bonus_b2_demo.txt | .\clede.exe
```

### B-4: Greedy Service Windows

**Implemented by:** Nuran Bayramov

**Description:** Service windows are added for vehicles. A greedy algorithm selects the maximum number of non-overlapping windows for each vehicle.

**Commands:**
- `ADD_WINDOW V1 W1 1 4` - Adds a service window.
- `SHOW_WINDOWS` - Lists the windows.
- `PLAN_WINDOWS V1` - Selects compatible windows for V1.
- `CLEAR_WINDOWS` - Removes all windows.

**Example:**

| Operation | Result | Count |
|---|---|---|
| Plan V1 (6 windows) | W1 [1,4), W4 [4,7), W6 [7,11) | 3 of 6 |
| Plan V2 (1 window) | X1 [0,20) | 1 of 1 |
| Clear windows | All windows removed | 0 remaining |

The demo also checks invalid time intervals, duplicate window IDs, negative values, and unknown vehicles.

**Demo (PowerShell):**

```powershell
Get-Content samples/bonus_b4_demo.txt | .\clede.exe
```

## 4. Team Contributions

### Ayan Isgandarova

- Package BST
- Vehicle Linked List
- Campus Graph and Dijkstra's algorithm
- Unit tests for assigned modules
- B-2 Dynamic Road Closures
- B-2 tests and demo

### Nuran Bayramov

- Routine FIFO Queue and Emergency Max Heap
- Dispatcher and Audit Log
- Command-line interface
- Unit and integration tests for assigned modules
- B-4 Greedy Service Windows
- B-4 tests and demo
- Makefile

**Shared work:** Integration and final testing of the complete program.

## 5. Compilation

**Requirements:** C++17 and g++.

Run this command from the project folder:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o clede.exe
```

Start the program:

```powershell
.\clede.exe
```

The program accepts one command per line.

## 6. Running the Main Scenario

The main reference scenario can be run with:

```powershell
Get-Content samples/reference_scenario.txt | .\clede.exe
```

In this example, emergency request E1 is assigned to vehicle V1 using route A-B-C-D with a total cost of 7.

The two bonus demo commands are included in Section 3.

## 7. Command Syntax

The program accepts the following commands:

| Command | Syntax |
|---|---|
| Add vertex | `ADD_VERTEX A` |
| Add road | `ADD_EDGE A B 2` |
| Close road (B-2) | `CLOSE_EDGE A B` |
| Open road (B-2) | `OPEN_EDGE A B` |
| Add package | `ADD_PACKAGE P1 C` |
| Delete package | `DEL_PACKAGE P1` |
| Add vehicle | `ADD_VEHICLE V1 A RE` |
| Delete vehicle | `DEL_VEHICLE V1` |
| Add routine request | `ADD_ROUTINE R1 P1` |
| Add emergency request | `ADD_EMERGENCY E1 D 5` |
| Dispatch request | `DISPATCH` |
| Complete request | `COMPLETE E1` |
| Cancel request | `CANCEL R1` |
| Show shortest route | `SHOW_ROUTE A D` |
| Show requests | `SHOW_REQUESTS` |
| Show vehicles | `SHOW_VEHICLES` |
| Show packages | `SHOW_PACKAGES` |
| Show audit log | `SHOW_LOG` |
| Add service window (B-4) | `ADD_WINDOW V1 W1 1 4` |
| Show service windows (B-4) | `SHOW_WINDOWS` |
| Plan service windows (B-4) | `PLAN_WINDOWS V1` |
| Clear service windows (B-4) | `CLEAR_WINDOWS` |

Vehicle capabilities: R = routine, E = emergency, RE = both.

Emergency urgency must be between 1 and 5.

Road weights must be non-negative integers.

### Main Integration Tests

**Compile:**

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic tests/run_tests.cpp src/package_bst.cpp src/vehicle_list.cpp src/campus_graph.cpp src/routine_queue.cpp src/emergency_heap.cpp src/audit_log.cpp src/dispatcher.cpp src/service_windows.cpp -o run_tests.exe
```

**Run:**

```powershell
.\run_tests.exe
```

### B-2: Dynamic Road Closures Tests

**Compile:**

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_road_closures.cpp src/campus_graph.cpp -o test_road_closures.exe
```

**Run:**

```powershell
.\test_road_closures.exe
```

**Checks:** Closing and reopening roads, alternative routes, unreachable destinations, and invalid operations.

### B-4: Greedy Service Windows Tests

**Compile:**

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_service_windows.cpp src/service_windows.cpp -o test_service_windows.exe
```

**Run:**

```powershell
.\test_service_windows.exe
```

**Checks:** Selecting non-overlapping windows, multiple vehicles, invalid time intervals, and duplicate window IDs.

Additional unit test files for individual modules are available in the `tests` folder.

## 8. Project Structure

- `src/` - Source code and header files for the program and both bonuses.
- `tests/` - Unit tests, integration tests, and bonus tests.
- `samples/` - Main reference scenario and B-2/B-4 demo files.
- `Makefile` - Build and test commands.
- `README.md` - Project information and instructions.

## 9. Conclusion

CLEDE combines BSTs, linked lists, queues, heaps, graphs, Dijkstra's algorithm, and greedy scheduling in one campus logistics application. It includes a command-line interface, tests, and two bonus features.
