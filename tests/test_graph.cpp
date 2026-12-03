#include <iostream>
#include <cassert>
#include "../src/campus_graph.hpp"

using namespace std;

int main() {

    CampusGraph graph;

    // Test 1: Add vertices
    assert(graph.addVertex("A") == true);
    assert(graph.addVertex("B") == true);
    assert(graph.addVertex("C") == true);
    assert(graph.addVertex("D") == true);

    assert(graph.addVertex("A") == false);
    assert(graph.addVertex("") == false);

    cout << "Test 1 passed: Add vertices" << endl;

    // Test 2: Add edges
    assert(graph.addEdge("A", "B", 2) == true);
    assert(graph.addEdge("B", "C", 3) == true);
    assert(graph.addEdge("A", "C", 8) == true);
    assert(graph.addEdge("C", "D", 2) == true);
    assert(graph.addEdge("B", "D", 7) == true);

    cout << "Test 2 passed: Add edges" << endl;

    // Test 3: Shortest path
    RouteResult result = graph.shortestPath("A", "D");

    assert(result.reachable == true);
    assert(result.total_cost == 7);

    vector<string> expected = {"A", "B", "C", "D"};
    assert(result.path == expected);

    cout << "Test 3 passed: Shortest path" << endl;

    // Test 4: Same start and destination
    RouteResult same = graph.shortestPath("A", "A");

    assert(same.reachable == true);
    assert(same.total_cost == 0);
    assert(same.path.size() == 1);
    assert(same.path[0] == "A");

    cout << "Test 4 passed: Same vertex" << endl;

    // Test 5: Invalid edges
    assert(graph.addEdge("A", "B", -2) == false);
    assert(graph.addEdge("A", "B", 5) == false);
    assert(graph.addEdge("A", "X", 3) == false);

    cout << "Test 5 passed: Invalid edges" << endl;

    // Test 6: Unreachable vertex
    graph.addVertex("E");

    RouteResult missing = graph.shortestPath("A", "E");

    assert(missing.reachable == false);
    assert(missing.total_cost == -1);
    assert(missing.path.empty());

    cout << "Test 6 passed: Unreachable vertex" << endl;

    // Test 7: Zero weight edge
    CampusGraph graph2;

    graph2.addVertex("X");
    graph2.addVertex("Y");

    assert(graph2.addEdge("X", "Y", 0) == true);

    RouteResult zero = graph2.shortestPath("X", "Y");

    assert(zero.reachable == true);
    assert(zero.total_cost == 0);

    cout << "Test 7 passed: Zero weight edge" << endl;

    // Test 8: Equal cost paths
    CampusGraph graph3;

    graph3.addVertex("A");
    graph3.addVertex("B");
    graph3.addVertex("C");
    graph3.addVertex("D");

    graph3.addEdge("A", "B", 2);
    graph3.addEdge("A", "C", 2);
    graph3.addEdge("B", "D", 2);
    graph3.addEdge("C", "D", 2);

    RouteResult tie = graph3.shortestPath("A", "D");

    assert(tie.reachable == true);
    assert(tie.total_cost == 4);

    vector<string> expectedTie = {"A", "B", "D"};
    assert(tie.path == expectedTie);

    cout << "Test 8 passed: Equal cost paths" << endl;

    cout << "All Graph tests passed!" << endl;

    return 0;
}
