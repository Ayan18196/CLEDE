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
