# CLEDE - Campus Logistics and Emergency Dispatch Engine

## Project Information

**Course:** CSCI 2304 - Data Structures and Algorithms  
**Language:** C++17

**Team Members:**
- Ayan Isgandarova - 18196
- Nuran Bayramov - 20546

## 1. About the Project

CLEDE is a console-based program that we developed for our Data Structures and Algorithms course.

The program manages packages, vehicles, delivery requests, emergency requests, and roads on a campus.

We used different data structures to handle these tasks. For example, packages are stored in a Binary Search Tree, vehicles are stored in a Linked List, and Dijkstra's algorithm is used to find the shortest route.

Emergency requests are handled before routine requests.

## 2. Data Structures We Used

### Binary Search Tree (BST)

We used a BST to store packages. It allows us to add, search, and delete packages and find their destinations.

### Singly Linked List

We used a singly linked list to manage vehicles.

The program can add and remove vehicles, search for a vehicle, and update its status when it is assigned or completes a request.

### FIFO Queue

Routine requests are stored in a queue.

The first routine request added will be the first one processed.

### Max Heap

Emergency requests are stored in a max heap.

Requests with higher urgency are given higher priority.

### Graph and Dijkstra

We used an undirected weighted graph to represent campus roads.

Dijkstra's algorithm finds the shortest path between two locations.

### Dispatcher

The dispatcher connects the different parts of the project.

It checks the requests, finds available vehicles, and assigns a suitable vehicle using the calculated routes.

### Doubly Linked List

We used a doubly linked list for the Audit Log.

The log keeps a record of the commands and whether they were successful or not.

## 3. Bonus Features

We implemented two bonus features.

### B-2: Dynamic Road Closures

**Implemented by Ayan Isgandarova**

For this bonus, I added a feature that allows roads to be closed and opened again.

The new commands are:

- `CLOSE_EDGE A B`
- `OPEN_EDGE A B`

When a road is closed, Dijkstra's algorithm does not use it. The program tries to find another route.

For example:

| Action | Route | Cost |
|---|---|---|
| Original route | A-B-C-D | 7 |
| Close B-C | A-B-D | 9 |
| Close B-D | A-C-D | 10 |
| Close A-C | Unreachable | - |
| Open B-C | A-B-C-D | 7 |

I also added tests to check that road closures work correctly.

### B-4: Greedy Service Windows

**Implemented by Nuran Bayramov**

This bonus uses a greedy algorithm to choose non-overlapping service windows for vehicles.

The commands are:

- `ADD_WINDOW`
- `SHOW_WINDOWS`
- `PLAN_WINDOWS`
- `CLEAR_WINDOWS`

The program tries to select the maximum number of compatible service windows.

## 4. Our Contributions

### Ayan Isgandarova

I worked on:

- Package BST
- Vehicle Linked List
- Campus Graph
- Dijkstra's shortest path algorithm
- Unit tests for my modules
- Bonus B-2: Dynamic Road Closures
- Tests and demo for B-2

### Nuran Bayramov

Nuran worked on:

- Routine Queue
- Emergency Max Heap
- Dispatcher
- Audit Log
- Command-line interface
- Integration tests
- Bonus B-4: Greedy Service Windows
- B-4 tests and demo
- Makefile

We also worked on checking that our parts run together correctly.

## 5. How to Compile

We used C++17 and the g++ compiler.

To compile the whole project, open a terminal in the CLEDE folder and run:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o clede.exe
```

To start the program:

```powershell
.\clede.exe
```

The program reads commands from the terminal.

## 6. How to Run the Examples

We included sample files to test the program.

**Main project example:**

```powershell
Get-Content samples/reference_scenario.txt | .\clede.exe
```

**Bonus B-2 example:**

```powershell
Get-Content samples/bonus_b2_demo.txt | .\clede.exe
```

**Bonus B-4 example:**

```powershell
Get-Content samples/bonus_b4_demo.txt | .\clede.exe
```

These commands are for Windows PowerShell.

## 7. Testing

We wrote tests for our data structures and the main parts of the project.

### Main Tests

Compile:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic tests/run_tests.cpp src/package_bst.cpp src/vehicle_list.cpp src/campus_graph.cpp src/routine_queue.cpp src/emergency_heap.cpp src/audit_log.cpp src/dispatcher.cpp src/service_windows.cpp -o run_tests.exe
```

Run:

```powershell
.\run_tests.exe
```

### B-2 Road Closure Tests

Compile:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic tests/test_road_closures.cpp src/campus_graph.cpp -o test_road_closures.exe
```

Run:

```powershell
.\test_road_closures.exe
```

For this bonus, we tested closing and reopening roads, alternative routes, unreachable locations, and invalid operations.

The project also includes separate test files for the other modules and Bonus B-4.

## 8. Project Files

**src/** - Contains the C++ source code and header files.

- `models.hpp`
- `package_bst.hpp / .cpp`
- `vehicle_list.hpp / .cpp`
- `campus_graph.hpp / .cpp`
- `routine_queue.hpp / .cpp`
- `emergency_heap.hpp / .cpp`
- `dispatcher.hpp / .cpp`
- `audit_log.hpp / .cpp`
- `service_windows.hpp / .cpp`
- `main.cpp`

**tests/** - Contains unit tests and integration tests.

**samples/** - Contains example commands for the main project and both bonuses.

**Makefile** - Contains build and test commands.

**README.md** - Explains the project and how to run it.

## 9. Conclusion

In this project, we used the data structures and algorithms that we learned during the course to build a campus delivery and emergency dispatch system.

We practiced working with BSTs, linked lists, queues, heaps, graphs, Dijkstra's algorithm, and greedy algorithms.

We also learned how to combine our separate parts into one program and test them together.