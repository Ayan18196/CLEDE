#include <cassert>
#include <iostream>
#include <sstream>
#include "../src/dispatcher.hpp"

int main() {
    CampusGraph graph;
    VehicleList vehicles;
    PackageBST packages;
    Dispatcher dispatcher(graph, vehicles, packages);

    std::string msg;

    // 1. Empty dispatcher checks
    assert(!dispatcher.dispatch(msg));
    assert(!dispatcher.complete("E1", msg));
    assert(!dispatcher.cancel("R1", msg));
    assert(dispatcher.getRequest("E1") == nullptr);
    assert(dispatcher.pendingRoutineCount() == 0);
    assert(dispatcher.pendingEmergencyCount() == 0);
    assert(dispatcher.getNextArrivalSeq() == 1);
    assert(dispatcher.getNextEventId() == 1);
    assert(!dispatcher.isPackageReferencedActive("P1"));

    // 2. Build reference map: A-B 2, B-C 3, A-C 8, C-D 2, B-D 7
    assert(graph.addVertex("A"));
    assert(graph.addVertex("B"));
    assert(graph.addVertex("C"));
    assert(graph.addVertex("D"));

    assert(graph.addEdge("A", "B", 2));
    assert(graph.addEdge("B", "C", 3));
    assert(graph.addEdge("A", "C", 8));
    assert(graph.addEdge("C", "D", 2));
    assert(graph.addEdge("B", "D", 7));

    // Add package P1 at C and vehicle V1 at A with [RE] capability
    assert(packages.insert(Package{"P1", "C"}));
    assert(vehicles.insert(Vehicle{"V1", "A", true, true, VehicleStatus::AVAILABLE}));

    // 3. Create routine R1 -> P1 (seq 1) and emergency E1 -> D urgency 5 (seq 2)
    assert(dispatcher.addRoutine("R1", "P1", msg));
    assert(dispatcher.addEmergency("E1", "D", 5, msg));
    assert(dispatcher.getNextArrivalSeq() == 3);
    assert(dispatcher.pendingRoutineCount() == 1);
    assert(dispatcher.pendingEmergencyCount() == 1);
    assert(dispatcher.isPackageReferencedActive("P1"));

    // Duplicate request IDs must fail (and must not use up an arrival_seq)
    assert(!dispatcher.addEmergency("R1", "B", 2, msg));
    assert(!dispatcher.addRoutine("R1", "P1", msg));
    assert(dispatcher.getNextArrivalSeq() == 3);

    // 4. First DISPATCH assigns E1 to V1 via A-B-C-D (cost 7), V1 becomes BUSY at A
    assert(dispatcher.dispatch(msg));
    const Request* e1 = dispatcher.getRequest("E1");
    const Request* r1 = dispatcher.getRequest("R1");
    const Vehicle* v1 = vehicles.find("V1");
    assert(e1 != nullptr && e1->status == RequestStatus::ASSIGNED);
    assert(e1->assigned_vehicle_id == "V1");
    assert(r1 != nullptr && r1->status == RequestStatus::PENDING);
    assert(v1 != nullptr && v1->status == VehicleStatus::BUSY);
    assert(v1->current_vertex == "A");

    // Cannot cancel an ASSIGNED request
    assert(!dispatcher.cancel("E1", msg));
    assert(e1->status == RequestStatus::ASSIGNED);

    // 5. COMPLETE E1 moves V1 to D and sets AVAILABLE; R1 remains PENDING
    assert(dispatcher.complete("E1", msg));
    assert(e1->status == RequestStatus::COMPLETED);
    assert(v1->status == VehicleStatus::AVAILABLE);
    assert(v1->current_vertex == "D");
    assert(r1->status == RequestStatus::PENDING);

    // 6. Non-blocking scan: unserviceable high emergency skipped for serviceable lower one
    assert(graph.addVertex("Z")); // disconnected vertex Z
    assert(dispatcher.addEmergency("E_UNREACHABLE", "Z", 5, msg));
    assert(dispatcher.addEmergency("E_OK", "C", 2, msg));
    assert(dispatcher.dispatch(msg));
    const Request* e_ok = dispatcher.getRequest("E_OK");
    const Request* e_unreach = dispatcher.getRequest("E_UNREACHABLE");
    assert(e_ok != nullptr && e_ok->status == RequestStatus::ASSIGNED);
    assert(e_unreach != nullptr && e_unreach->status == RequestStatus::PENDING);
    assert(dispatcher.complete("E_OK", msg));

    // 7. Cancel a PENDING routine request R2 and verify P2 is no longer active
    assert(packages.insert(Package{"P2", "B"}));
    assert(dispatcher.addRoutine("R2", "P2", msg));
    assert(dispatcher.isPackageReferencedActive("P2"));
    assert(dispatcher.cancel("R2", msg));
    const Request* r2 = dispatcher.getRequest("R2");
    assert(r2 != nullptr && r2->status == RequestStatus::CANCELLED);
    assert(!dispatcher.isPackageReferencedActive("P2"));

    // 8. AuditLog recording and showRequests output
    dispatcher.record("DISPATCH", AuditStatus::OK, "assigned E1 to V1");
    assert(dispatcher.getNextEventId() == 2);
    assert(dispatcher.getLog().size() == 1);

    std::ostringstream out;
    dispatcher.showRequests(out);
    assert(!out.str().empty());

    std::cout << "All Dispatcher tests passed!\n";
    return 0;
}