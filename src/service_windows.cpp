// Bonus B-4 tests: greedy service windows (earliest finish time first).
// Build:  see "Bonus extensions" in README.md
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "../src/service_windows.hpp"

static void testEmptyAndInvalidInput() {
    ServiceWindowPlanner p;
    std::string msg;

    assert(p.size() == 0);
    assert(p.planMaxWindows().empty());

    assert(!p.addWindow("", 1, 2, msg));       // empty id
    assert(!p.addWindow("W1", -1, 2, msg));    // negative start
    assert(!p.addWindow("W1", 3, 3, msg));     // zero length
    assert(!p.addWindow("W1", 5, 2, msg));     // end before start
    assert(p.size() == 0);

    assert(p.addWindow("W1", 1, 2, msg));
    assert(!p.addWindow("W1", 5, 9, msg));     // duplicate id
    assert(p.size() == 1);

    p.clear();
    assert(p.size() == 0);
}

// The long early window W3 must lose to several short ones:
// picking by earliest START would choose W3 and get only 1 window.
static void testGreedyBeatsEarliestStart() {
    ServiceWindowPlanner p;
    std::string msg;

    assert(p.addWindow("W3", 0, 10, msg));
    assert(p.addWindow("W1", 1, 4, msg));
    assert(p.addWindow("W2", 5, 7, msg));
    assert(p.addWindow("W4", 8, 11, msg));

    std::vector<ServiceWindow> plan = p.planMaxWindows();
    assert(plan.size() == 3);
    assert(plan[0].window_id == "W1");
    assert(plan[1].window_id == "W2");
    assert(plan[2].window_id == "W4");
}

// Endpoint rule: [1,4) and [4,7) touch at 4 and do NOT overlap.
// But [1,4) and [3,6) share the time 3..4 and DO overlap.
static void testEndpointRule() {
    ServiceWindowPlanner p;
    std::string msg;

    assert(p.addWindow("A", 1, 4, msg));
    assert(p.addWindow("B", 4, 7, msg));
    assert(p.planMaxWindows().size() == 2);

    ServiceWindowPlanner q;
    assert(q.addWindow("A", 1, 4, msg));
    assert(q.addWindow("C", 3, 6, msg));
    assert(q.planMaxWindows().size() == 1);
}

// Tie rule: same finish time -> the window added first is considered first.
static void testFinishTimeTie() {
    ServiceWindowPlanner p;
    std::string msg;

    assert(p.addWindow("LATE_START", 3, 6, msg));    // added first
    assert(p.addWindow("EARLY_START", 1, 6, msg));   // same finish

    std::vector<ServiceWindow> plan = p.planMaxWindows();
    assert(plan.size() == 1);
    assert(plan[0].window_id == "LATE_START");

    // Reverse the adding order and the winner changes.
    ServiceWindowPlanner q;
    assert(q.addWindow("EARLY_START", 1, 6, msg));
    assert(q.addWindow("LATE_START", 3, 6, msg));
    assert(q.planMaxWindows()[0].window_id == "EARLY_START");
}

static void testDemoExample() {
    ServiceWindowPlanner p;
    std::string msg;

    assert(p.addWindow("W1", 1, 4, msg));
    assert(p.addWindow("W2", 3, 6, msg));
    assert(p.addWindow("W3", 0, 10, msg));
    assert(p.addWindow("W4", 4, 7, msg));
    assert(p.addWindow("W5", 6, 9, msg));
    assert(p.addWindow("W6", 7, 11, msg));

    std::vector<ServiceWindow> plan = p.planMaxWindows();
    assert(plan.size() == 3);
    assert(plan[0].window_id == "W1");
    assert(plan[1].window_id == "W4");
    assert(plan[2].window_id == "W6");

    // planning does not change the stored windows
    assert(p.size() == 6);
    assert(p.getAt(0).window_id == "W1");
}

int main() {
    testEmptyAndInvalidInput();
    testGreedyBeatsEarliestStart();
    testEndpointRule();
    testFinishTimeTie();
    testDemoExample();

    std::cout << "All B-4 tests passed!\n";
    return 0;
}