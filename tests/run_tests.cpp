#include <cassert>
#include <iostream>
#include <sstream>
#include "../src/routine_queue.hpp"
#include "../src/emergency_heap.hpp"
#include "../src/audit_log.hpp"
#include "../src/dispatcher.hpp"

static void testRoutineQueue() {
    RoutineQueue q;
    assert(q.isEmpty());
    assert(q.size() == 0);
    assert(q.front() == nullptr);
    assert(q.dequeue() == nullptr);
    assert(!q.removeById("R1"));

    Request r1{"R1", RequestType::ROUTINE, "A", 1, RequestStatus::PENDING, "P1", 0, ""};
    Request r2{"R2", RequestType::ROUTINE, "B", 2, RequestStatus::PENDING, "P2", 0, ""};
    Request r3{"R3", RequestType::ROUTINE, "C", 3, RequestStatus::PENDING, "P3", 0, ""};

    q.enqueue(&r1);
    q.enqueue(&r2);
    q.enqueue(&r3);
    assert(q.size() == 3);
    assert(q.front() == &r1);

    assert(q.removeById("R2"));
    assert(q.size() == 2);
    assert(q.getAt(0) == &r1);
    assert(q.getAt(1) == &r3);

    assert(q.dequeue() == &r1);
    assert(q.dequeue() == &r3);
    assert(q.isEmpty());
}

static void testEmergencyHeap() {
    EmergencyHeap heap;
    assert(heap.isEmpty());
    assert(heap.peek() == nullptr);
    assert(heap.extractMax() == nullptr);

    Request e1{"E1", RequestType::EMERGENCY, "D", 1, RequestStatus::PENDING, "", 3, ""};
    Request e2{"E2", RequestType::EMERGENCY, "B", 2, RequestStatus::PENDING, "", 5, ""};
    Request e3{"E3", RequestType::EMERGENCY, "C", 3, RequestStatus::PENDING, "", 5, ""};
    Request e4{"E4", RequestType::EMERGENCY, "A", 4, RequestStatus::PENDING, "", 1, ""};

    heap.insert(&e1);
    heap.insert(&e2);
    heap.insert(&e3);
    heap.insert(&e4);

    // Urgency 5 beats urgency 3; E2 (seq 2) beats E3 (seq 3)
    assert(heap.extractMax() == &e2);
    assert(heap.extractMax() == &e3);
    assert(heap.removeById("E1"));
    assert(heap.extractMax() == &e4);
    assert(heap.isEmpty());
}

static void testAuditLog() {
    AuditLog log;
    assert(log.isEmpty());
    assert(log.first() == nullptr);
    assert(log.last() == nullptr);

    log.append(1, "ADD_VERTEX", AuditStatus::OK, "added A");
    log.append(2, "DISPATCH", AuditStatus::ERROR, "no pending requests");

    assert(log.size() == 2);
    assert(log.first()->event_id == 1);
    assert(log.last()->event_id == 2);
    assert(AuditLog::format(*log.first()) == "[1] ADD_VERTEX OK: added A");

    std::ostringstream fwd;
    log.print(fwd);
    assert(fwd.str() == "[1] ADD_VERTEX OK: added A\n[2] DISPATCH ERROR: no pending requests\n");

    std::ostringstream rev;
    log.printReverse(rev);
    assert(rev.str() == "[2] DISPATCH ERROR: no pending requests\n[1] ADD_VERTEX OK: added A\n");
}

static void testReferenceAndEdgeCases() {
    CampusGraph graph;
    VehicleList vehicles;
    PackageBST packages;
    Dispatcher dispatcher(graph, vehicles, packages);
    std::string msg;

    assert(graph.addVertex("A"));
    assert(graph.addVertex("B"));
    assert(graph.addVertex("C"));
    assert(graph.addVertex("D"));
    assert(graph.addVertex("Z")); // unreachable vertex

    assert(graph.addEdge("A", "B", 2));
    assert(graph.addEdge("B", "C", 3));
    assert(graph.addEdge("A", "C", 8));
    assert(graph.addEdge("C", "D", 2));
    assert(graph.addEdge("B", "D", 7));

    assert(packages.insert(Package{"P1", "C"}));
    assert(vehicles.insert(Vehicle{"V1", "A", true, true, VehicleStatus::AVAILABLE}));

    assert(dispatcher.addRoutine("R1", "P1", msg));
    assert(dispatcher.addEmergency("E1", "D", 5, msg));
    assert(dispatcher.isPackageReferencedActive("P1"));

    // First DISPATCH: E1 -> V1 via A-B-C-D (cost 7); V1 busy at A; R1 still pending
    assert(dispatcher.dispatch(msg));
    const Request* e1 = dispatcher.getRequest("E1");
    const Request* r1 = dispatcher.getRequest("R1");
    const Vehicle* v1 = vehicles.find("V1");
    assert(e1 != nullptr && e1->status == RequestStatus::ASSIGNED && e1->assigned_vehicle_id == "V1");
    assert(r1 != nullptr && r1->status == RequestStatus::PENDING);
    assert(v1 != nullptr && v1->status == VehicleStatus::BUSY && v1->current_vertex == "A");
    assert(!dispatcher.cancel("E1", msg)); // cannot cancel ASSIGNED

    // COMPLETE E1: V1 moves to D and becomes AVAILABLE; R1 still pending
    assert(dispatcher.complete("E1", msg));
    assert(e1->status == RequestStatus::COMPLETED);
    assert(v1->status == VehicleStatus::AVAILABLE && v1->current_vertex == "D");
    assert(r1->status == RequestStatus::PENDING);

    // Non-blocking scan: high-urgency unreachable E_BAD is skipped for serviceable E_GOOD
    assert(dispatcher.addEmergency("E_BAD", "Z", 5, msg));
    assert(dispatcher.addEmergency("E_GOOD", "B", 2, msg));
    assert(dispatcher.dispatch(msg));
    assert(dispatcher.getRequest("E_GOOD")->status == RequestStatus::ASSIGNED);
    assert(dispatcher.getRequest("E_BAD")->status == RequestStatus::PENDING);
    assert(dispatcher.complete("E_GOOD", msg));

    // Pending routine cancellation frees package reference
    assert(packages.insert(Package{"P2", "B"}));
    assert(dispatcher.addRoutine("R2", "P2", msg));
    assert(dispatcher.isPackageReferencedActive("P2"));
    assert(dispatcher.cancel("R2", msg));
    assert(dispatcher.getRequest("R2")->status == RequestStatus::CANCELLED);
    assert(!dispatcher.isPackageReferencedActive("P2"));
}

// Two vehicles at exactly the same route cost: the smaller vehicle_id must win,
// no matter which one was added to the list first.
static void testVehicleCostTieBreak() {
    CampusGraph graph;
    VehicleList vehicles;
    PackageBST packages;
    Dispatcher dispatcher(graph, vehicles, packages);
    std::string msg;

    assert(graph.addVertex("A"));
    assert(graph.addVertex("B"));
    assert(graph.addVertex("C"));
    assert(graph.addEdge("A", "C", 5));
    assert(graph.addEdge("B", "C", 5));

    // The larger id (V2) is inserted first on purpose.
    assert(vehicles.insert(Vehicle{"V2", "A", true, true, VehicleStatus::AVAILABLE}));
    assert(vehicles.insert(Vehicle{"V1", "B", true, true, VehicleStatus::AVAILABLE}));

    assert(dispatcher.addEmergency("E1", "C", 3, msg));
    assert(dispatcher.dispatch(msg));
    assert(dispatcher.getRequest("E1")->assigned_vehicle_id == "V1");
    assert(vehicles.find("V1")->status == VehicleStatus::BUSY);
    assert(vehicles.find("V2")->status == VehicleStatus::AVAILABLE);

    // The remaining vehicle takes the next request.
    assert(dispatcher.addEmergency("E2", "C", 3, msg));
    assert(dispatcher.dispatch(msg));
    assert(dispatcher.getRequest("E2")->assigned_vehicle_id == "V2");
}

// An unserviceable routine request at the front must not block the ones behind
// it, and it must keep its place in line (ahead of later arrivals).
static void testSkippedRoutineKeepsOrder() {
    CampusGraph graph;
    VehicleList vehicles;
    PackageBST packages;
    Dispatcher dispatcher(graph, vehicles, packages);
    std::string msg;

    assert(graph.addVertex("A"));
    assert(graph.addVertex("B"));
    assert(graph.addVertex("Z"));        // not connected to anything yet
    assert(graph.addEdge("A", "B", 1));

    assert(packages.insert(Package{"P1", "Z"}));
    assert(packages.insert(Package{"P2", "B"}));
    assert(packages.insert(Package{"P3", "B"}));
    assert(vehicles.insert(Vehicle{"V1", "A", true, false, VehicleStatus::AVAILABLE}));

    assert(dispatcher.addRoutine("R1", "P1", msg));   // arrives first, unreachable
    assert(dispatcher.addRoutine("R2", "P2", msg));
    assert(dispatcher.addRoutine("R3", "P3", msg));   // queue order: R1, R2, R3

    // R1 is skipped, R2 is served.
    assert(dispatcher.dispatch(msg));
    assert(dispatcher.getRequest("R2")->status == RequestStatus::ASSIGNED);
    assert(dispatcher.getRequest("R1")->status == RequestStatus::PENDING);
    assert(dispatcher.pendingRoutineCount() == 2);

    // Free the vehicle, then make Z reachable.
    assert(dispatcher.complete("R2", msg));
    assert(graph.addEdge("B", "Z", 1));

    // R1 is still ahead of R3, so R1 must be dispatched first.
    assert(dispatcher.dispatch(msg));
    assert(dispatcher.getRequest("R1")->status == RequestStatus::ASSIGNED);
    assert(dispatcher.getRequest("R3")->status == RequestStatus::PENDING);
}

// A package may be used by several requests. It stays protected from deletion
// until ALL of them are completed or cancelled.
static void testPackageSharedByRequests() {
    CampusGraph graph;
    VehicleList vehicles;
    PackageBST packages;
    Dispatcher dispatcher(graph, vehicles, packages);
    std::string msg;

    assert(graph.addVertex("A"));
    assert(graph.addVertex("B"));
    assert(graph.addEdge("A", "B", 1));
    assert(packages.insert(Package{"P1", "B"}));
    assert(vehicles.insert(Vehicle{"V1", "A", true, false, VehicleStatus::AVAILABLE}));

    assert(dispatcher.addRoutine("R1", "P1", msg));
    assert(dispatcher.addRoutine("R2", "P1", msg));   // same package, allowed
    assert(dispatcher.getNextArrivalSeq() == 3);

    assert(dispatcher.cancel("R2", msg));
    assert(dispatcher.isPackageReferencedActive("P1"));    // R1 still uses it

    assert(dispatcher.dispatch(msg));                      // R1 assigned
    assert(dispatcher.isPackageReferencedActive("P1"));
    assert(dispatcher.complete("R1", msg));
    assert(!dispatcher.isPackageReferencedActive("P1"));   // now safe to delete
}

int main() {
    testRoutineQueue();
    testEmergencyHeap();
    testAuditLog();
    testReferenceAndEdgeCases();
    testVehicleCostTieBreak();
    testSkippedRoutineKeepsOrder();
    testPackageSharedByRequests();
    std::cout << "All CLEDE tests passed!\n";
    return 0;
}