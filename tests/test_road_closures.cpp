#include "../src/campus_graph.hpp"
#include <cassert>
#include <iostream>

int main() {
    CampusGraph graph;

    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addVertex("D");

    assert(graph.addEdge("A", "B", 2));
    assert(graph.addEdge("B", "C", 3));
    assert(graph.addEdge("A", "C", 8));
    assert(graph.addEdge("C", "D", 2));
    assert(graph.addEdge("B", "D", 7));

    // Normal shortest path
    assert(graph.shortestPath("A", "D").total_cost == 7);

    // Close B-C
    assert(graph.closeEdge("B", "C"));
    assert(!graph.closeEdge("C", "B"));
    assert(graph.shortestPath("A", "D").total_cost == 9);

    // Close B-D
    assert(graph.closeEdge("B", "D"));
    assert(graph.shortestPath("A", "D").total_cost == 10);

    // No available path
    assert(graph.closeEdge("A", "C"));

    RouteResult blocked = graph.shortestPath("A", "D");

    assert(!blocked.reachable);
    assert(blocked.total_cost == -1);

    // Open B-C again
    assert(graph.openEdge("C", "B"));
    assert(graph.shortestPath("A", "D").total_cost == 7);

    // Invalid operations
    assert(!graph.openEdge("B", "C"));
    assert(!graph.closeEdge("A", "Z"));
    assert(!graph.closeEdge("A", "D"));
    assert(!graph.openEdge("A", "D"));

    // Restore other roads
    assert(graph.openEdge("B", "D"));
    assert(graph.openEdge("A", "C"));
    assert(graph.shortestPath("A", "D").total_cost == 7);

    std::cout << "All B-2 road closure tests passed!\n";

    return 0;
}