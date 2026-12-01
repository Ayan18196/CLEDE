#include "vehicle_list.hpp"

VehicleList::VehicleList() {
    head = nullptr;
}

bool VehicleList::insert(const Vehicle& vehicle) {
    if (vehicle.vehicle_id.empty()) {
        return false;
    }

    if (vehicle.current_vertex.empty()) {
        return false;
    }

    if (!vehicle.can_routine && !vehicle.can_emergency) {
        return false;
    }

    if (find(vehicle.vehicle_id) != nullptr) {
        return false;
    }

    Node* newNode = new Node{vehicle, nullptr};
    newNode->data.status = VehicleStatus::AVAILABLE;

    if (head == nullptr) {
        head = newNode;
        return true;
    }

    Node* current = head;

    while (current->next != nullptr) {
        current = current->next;
    }

    current->next = newNode;
    return true;
}

Vehicle* VehicleList::find(const std::string& id) const {
    Node* current = head;

    while (current != nullptr) {
        if (current->data.vehicle_id == id) {
            return &(current->data);
        }

        current = current->next;
    }

    return nullptr;
}

bool VehicleList::setBusy(const std::string& id) {
    Vehicle* vehicle = find(id);

    if (vehicle == nullptr) {
        return false;
    }

    if (vehicle->status == VehicleStatus::BUSY) {
        return false;
    }

    vehicle->status = VehicleStatus::BUSY;
    return true;
}

bool VehicleList::completeTrip(const std::string& id, const std::string& new_vertex) {
    Vehicle* vehicle = find(id);

    if (vehicle == nullptr || new_vertex.empty()) {
        return false;
    }

    if (vehicle->status != VehicleStatus::BUSY) {
        return false;
    }

    vehicle->current_vertex = new_vertex;
    vehicle->status = VehicleStatus::AVAILABLE;

    return true;
}

bool VehicleList::remove(const std::string& id) {
    Node* current = head;
    Node* previous = nullptr;

    while (current != nullptr) {
        if (current->data.vehicle_id == id) {
            if (current->data.status == VehicleStatus::BUSY) {
                return false;
            }

            if (previous == nullptr) {
                head = current->next;
            }
            else {
                previous->next = current->next;
            }

            delete current;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

VehicleList::~VehicleList() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

std::vector<Vehicle*> VehicleList::getAllDeterministic() const {
    std::vector<Vehicle*> vehicles;

    Node* current = head;

    while (current != nullptr) {
        vehicles.push_back(&current->data);
        current = current->next;
    }

    for (size_t i = 0; i < vehicles.size(); i++) {
        for (size_t j = i + 1; j < vehicles.size(); j++) {
            if (vehicles[j]->vehicle_id < vehicles[i]->vehicle_id) {
                Vehicle* temp = vehicles[i];
                vehicles[i] = vehicles[j];
                vehicles[j] = temp;
            }
        }
    }

    return vehicles;
}

