#pragma once
#include <string>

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
