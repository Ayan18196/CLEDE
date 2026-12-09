// Bonus B-4 tests: greedy service windows per vehicle (earliest finish time first).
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
    assert(p.countFor("V1") == 0);
    assert(p.planMaxWindows("V1").empty());

    assert(!p.addWindow("", "W1", 1, 2, msg));        // empty vehicle id
    assert(!p.addWindow("V1", "", 1, 2, msg));        // empty window id
    assert(!p.addWindow("V1", "W1", -1, 2, msg));     // negative start
    assert(!p.addWindow("V1", "W1", 3, 3, msg));      // zero length
    assert(!p.addWindow("V1", "W1", 5, 2, msg));      // end before start
    assert(p.size() == 0);

    assert(p.addWindow("V1", "W1", 1, 2, msg));
    assert(!p.addWindow("V1", "W1", 5, 9, msg));      // duplicate window id on same vehicle
    assert(!p.addWindow("V2", "W1", 5, 9, msg));      // window ids are unique across all vehicles
    assert(p.size() == 1);
    assert(p.countFor("V1") == 1);
    assert(p.countFor("V2") == 0);

    p.clear();
    assert(p.size() == 0);
    assert(p.countFor("V1") == 0);
    assert(p.planMaxWindows("V1").empty());
}

// The long early window W3 must lose to several short ones:
// picking by earliest START would choose W3 and get only 1 window.
static void testGreedyBeatsEarliestStart() {
    ServiceWindowPlanner p;
    std::string msg;

    assert(p.addWindow("V1", "W3", 0, 10, msg));
    assert(p.addWindow("V1", "W1", 1, 4, msg));
    assert(p.addWindow("V1", "W2", 5, 7, msg));
    assert(p.addWindow("V1", "W4", 8, 11, msg));

    std::vector<ServiceWindow> plan = p.planMaxWindows("V1");
    assert(plan.size() == 3);
    assert(plan[0].window_id == "W1");
    assert(plan[0].vehicle_id == "V1");
    assert(plan[1].window_id == "W2");
    assert(plan[2].window_id == "W4");
}

// Endpoint rule: [1,4) and [4,7) touch at 4 and do NOT overlap.
// But [1,4) and [3,6) share the time 3..4 and DO overlap.
static void testEndpointRule() {
    ServiceWindowPlanner p;
    std::string msg;

    assert(p.addWindow("V1", "A", 1, 4, msg));
    assert(p.addWindow("V1", "B", 4, 7, msg));
    assert(p.planMaxWindows("V1").size() == 2);

    ServiceWindowPlanner q;
    assert(q.addWindow("V1", "A", 1, 4, msg));
    assert(q.addWindow("V1", "C", 3, 6, msg));
    assert(q.planMaxWindows("V1").size() == 1);
}

// Tie rule: same finish time -> the window added first is considered first.
static void testFinishTimeTie() {
    ServiceWindowPlanner p;
    std::string msg;

    assert(p.addWindow("V1", "LATE_START", 3, 6, msg));    // added first
    assert(p.addWindow("V1", "EARLY_START", 1, 6, msg));   // same finish

    std::vector<ServiceWindow> plan = p.planMaxWindows("V1");
    assert(plan.size() == 1);
    assert(plan[0].window_id == "LATE_START");

    // Reverse the adding order and the winner changes.
    ServiceWindowPlanner q;
    assert(q.addWindow("V1", "EARLY_START", 1, 6, msg));
    assert(q.addWindow("V1", "LATE_START", 3, 6, msg));
    assert(q.planMaxWindows("V1")[0].window_id == "EARLY_START");
}

static void testVehicleIsolationAndDemoExample() {
    ServiceWindowPlanner p;
    std::string msg;

    assert(p.addWindow("V1", "W1", 1, 4, msg));
    assert(p.addWindow("V1", "W2", 3, 6, msg));
    assert(p.addWindow("V1", "W3", 0, 10, msg));
    assert(p.addWindow("V1", "W4", 4, 7, msg));
    assert(p.addWindow("V1", "W5", 6, 9, msg));
    assert(p.addWindow("V1", "W6", 7, 11, msg));
    assert(p.addWindow("V2", "X1", 0, 20, msg));

    assert(p.size() == 7);
    assert(p.countFor("V1") == 6);
    assert(p.countFor("V2") == 1);
    assert(p.countFor("V9") == 0);
    assert(p.planMaxWindows("V9").empty());

    std::vector<ServiceWindow> v1_plan = p.planMaxWindows("V1");
    assert(v1_plan.size() == 3);
    assert(v1_plan[0].window_id == "W1");
    assert(v1_plan[1].window_id == "W4");
    assert(v1_plan[2].window_id == "W6");

    std::vector<ServiceWindow> v2_plan = p.planMaxWindows("V2");
    assert(v2_plan.size() == 1);
    assert(v2_plan[0].window_id == "X1");
    assert(v2_plan[0].vehicle_id == "V2");

    // planning does not change the stored windows
    assert(p.size() == 7);
    assert(p.getAt(0).window_id == "W1");
    assert(p.getAt(0).vehicle_id == "V1");
}

int main() {
    testEmptyAndInvalidInput();
    testGreedyBeatsEarliestStart();
    testEndpointRule();
    testFinishTimeTie();
    testVehicleIsolationAndDemoExample();

    std::cout << "All B-4 tests passed!\n";
    return 0;
}