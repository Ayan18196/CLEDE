#pragma once
#include "models.hpp"
#include "campus_graph.hpp"
#include "vehicle_list.hpp"
#include "package_bst.hpp"
#include "routine_queue.hpp"
#include "emergency_heap.hpp"
#include "audit_log.hpp"
#include <iostream>
#include <string>
#include <vector>

// The Dispatcher is the "brain" of the request half of the project.
//  - It OWNS every canonical Request object (requests_), freed in ~Dispatcher().
//  - RoutineQueue and EmergencyHeap only hold non-owning pointers to them,
//    so a status change is made in exactly one place.
//  - It USES (but does not own) the graph, vehicle list and package BST.
//  - It owns the audit log and the two counters (arrival_seq, event_id).
//
// Every command-style method returns true on success, false on failure, and
// puts a human-readable explanation in `message`.
class Dispatcher {
private:
    CampusGraph& graph_;
    VehicleList& vehicles_;
    PackageBST& packages_;

    std::vector<Request*> requests_;   // owner of all requests, in creation order
    RoutineQueue routines_;
    EmergencyHeap emergencies_;
    AuditLog log_;

    int next_arrival_seq_;   // starts at 1, +1 per successfully created request
    int next_event_id_;      // starts at 1, +1 per command (even failed ones)

    Request* findRequest(const std::string& request_id) const;
    Vehicle* findBestVehicle(const Request& request, RouteResult& best_route) const;
    static std::string pathToString(const std::vector<std::string>& path);
    static std::string statusToString(RequestStatus status);

public:
    Dispatcher(CampusGraph& graph, VehicleList& vehicles, PackageBST& packages);
    ~Dispatcher();

    Dispatcher(const Dispatcher&) = delete;
    Dispatcher& operator=(const Dispatcher&) = delete;

    bool addRoutine(const std::string& request_id, const std::string& package_id,
                    std::string& message);
    bool addEmergency(const std::string& request_id, const std::string& destination,
                      int urgency, std::string& message);
    bool dispatch(std::string& message);
    bool complete(const std::string& request_id, std::string& message);
    bool cancel(const std::string& request_id, std::string& message);

    // Used by DEL_PACKAGE: true if a PENDING or ASSIGNED request uses this package.
    bool isPackageReferencedActive(const std::string& package_id) const;

    // Read-only lookups (handy for SHOW_* and for tests).
    const Request* getRequest(const std::string& request_id) const;
    int pendingRoutineCount() const;
    int pendingEmergencyCount() const;
    int getNextArrivalSeq() const;
    int getNextEventId() const;

    // Audit log: record() uses the current event id and then increments it.
    int record(const std::string& command_name, AuditStatus status,
               const std::string& detail);
    const AuditLog& getLog() const;

    void showRequests(std::ostream& out) const;
};