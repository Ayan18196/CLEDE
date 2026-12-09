#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "../src/service_windows.hpp"

static void testValidationAndStorage() {
    ServiceWindowPlanner planner;
    std::string msg;

    assert(planner.size() == 0);
    assert(planner.planMaxWindows().empty());

    // Empty id, negative start, end <= start, and duplicate id must fail
    assert(!planner.addWindow("", 0, 5, msg));
    assert(!planner.addWindow("W1", -1, 5, msg));
    assert(!planner.addWindow("W1", 5, 5, msg));
    assert(!planner.addWindow("W1", 8, 4, msg));

    assert(planner.addWindow("W1", 2, 6, msg));
    assert(planner.size() == 1);
    assert(planner.getAt(0).window_id == "W1");
    assert(planner.getAt(0).start == 2);
    assert(planner.getAt(0).end == 6);

    // Duplicate window_id is rejected and does not add a second entry
    assert(!planner.addWindow("W1", 1, 3, msg));
    assert(planner.size() == 1);

    planner.clear();
    assert(planner.size() == 0);
    assert(planner.planMaxWindows().empty());
}

static void testGreedyScheduleAndBoundaries() {
    ServiceWindowPlanner planner;
    std::string msg;

    // Classic interval scheduling with overlapping, nested, and touching windows:
    // W1 [1, 4), W2 [3, 5), W3 [0, 6), W4 [5, 7), W5 [4, 6)
    // Earliest-finish greedy picks W1 [1,4), then W2 [3,5) overlaps (3 < 4),
    // W5 [4,6) touches at 4 (4 >= 4), W4 [5,7) overlaps W5 (5 < 6) -> [W1, W5]
    assert(planner.addWindow("W1", 1, 4, msg));
    assert(planner.addWindow("W2", 3, 5, msg));
    assert(planner.addWindow("W3", 0, 6, msg));
    assert(planner.addWindow("W4", 5, 7, msg));
    assert(planner.addWindow("W5", 4, 6, msg));

    std::vector<ServiceWindow> chosen = planner.planMaxWindows();
    assert(chosen.size() == 2);
    assert(chosen[0].window_id == "W1");
    assert(chosen[1].window_id == "W5");
}

static void testEqualFinishTieOrder() {
    ServiceWindowPlanner planner;
    std::string msg;

    // Both finish at 10; W_FIRST is added before W_SECOND, so insertion sort
    // keeps W_FIRST ahead when both fit.
    assert(planner.addWindow("W_FIRST", 2, 10, msg));
    assert(planner.addWindow("W_SECOND", 4, 10, msg));

    std::vector<ServiceWindow> chosen = planner.planMaxWindows();
    assert(chosen.size() == 1);
    assert(chosen[0].window_id == "W_FIRST");
}

int main() {
    testValidationAndStorage();
    testGreedyScheduleAndBoundaries();
    testEqualFinishTieOrder();
    std::cout << "All ServiceWindowPlanner tests passed!\n";
    return 0;
}