#pragma once
#include <string>
#include <vector>

struct Package {
    std::string package_id;
    std::string destination;
};

enum class VehicleStatus {
    AVAILABLE,
    BUSY
};

struct Vehicle {
    std::string vehicle_id;
    std::string current_vertex;
    bool can_routine;
    bool can_emergency;
    VehicleStatus status = VehicleStatus::AVAILABLE;
};

struct RoadEdge {
    std::string to_vertex;
    int weight;
};

struct RouteResult {
    bool reachable = false;
    std::vector<std::string> path;
    int total_cost = -1;
};

enum class RequestType {
    ROUTINE,
    EMERGENCY
};

enum class RequestStatus {
    PENDING,
    ASSIGNED,
    COMPLETED,
    CANCELLED
};

struct Request {
    std::string request_id;
    RequestType type = RequestType::ROUTINE;
    std::string destination;
    int arrival_seq = 0;
    RequestStatus status = RequestStatus::PENDING;
    std::string package_id = "";          // only used by ROUTINE requests
    int urgency = 0;                      // 0 for ROUTINE, 1..5 for EMERGENCY
    std::string assigned_vehicle_id = ""; // empty until DISPATCH
};

enum class AuditStatus {
    OK,
    ERROR
};

struct AuditEntry {
    int event_id = 0;
    std::string command_name;
    AuditStatus status = AuditStatus::OK;
    std::string detail;
};