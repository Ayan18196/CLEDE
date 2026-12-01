#pragma once
#include "models.hpp"
#include <vector>

class VehicleList {
private:
    struct Node {
        Vehicle data;
        Node* next;
    };

    Node* head;

public:
    VehicleList();
    ~VehicleList();

    bool insert(const Vehicle& vehicle);
    Vehicle* find(const std::string& id) const;
    bool remove(const std::string& id);
    bool setBusy(const std::string& id);
    bool completeTrip(const std::string& id, const std::string& new_vertex);
    std::vector<Vehicle*> getAllDeterministic() const;
};
