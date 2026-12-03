#include <iostream>
#include <cassert>
#include "../src/vehicle_list.hpp"

using namespace std;

int main() {
    VehicleList vehicles;

    // Test 1: Empty list
    assert(vehicles.find("V1") == nullptr);
    assert(vehicles.remove("V1") == false);

    cout << "Test 1 passed: Empty list" << endl;

    // Test 2: Insert vehicles
    Vehicle v3 = {"V3", "C", true, false, VehicleStatus::AVAILABLE};
    Vehicle v1 = {"V1", "A", true, true, VehicleStatus::AVAILABLE};
    Vehicle v2 = {"V2", "B", false, true, VehicleStatus::AVAILABLE};

    assert(vehicles.insert(v3) == true);
    assert(vehicles.insert(v1) == true);
    assert(vehicles.insert(v2) == true);

    assert(vehicles.find("V1") != nullptr);
    assert(vehicles.find("V2") != nullptr);
    assert(vehicles.find("V9") == nullptr);

    cout << "Test 2 passed: Insert and find" << endl;

    // Test 3: Duplicate and invalid vehicles
    assert(vehicles.insert(v1) == false);

    Vehicle invalid = {"V4", "A", false, false, VehicleStatus::AVAILABLE};
    assert(vehicles.insert(invalid) == false);

    Vehicle emptyId = {"", "A", true, false, VehicleStatus::AVAILABLE};
    assert(vehicles.insert(emptyId) == false);

    cout << "Test 3 passed: Invalid vehicles" << endl;

    // Test 4: Set vehicle busy
    assert(vehicles.setBusy("V1") == true);
    assert(vehicles.find("V1")->status == VehicleStatus::BUSY);

    assert(vehicles.setBusy("V1") == false);
    assert(vehicles.remove("V1") == false);

    cout << "Test 4 passed: Busy status" << endl;

    // Test 5: Complete trip
    assert(vehicles.completeTrip("V1", "D") == true);

    assert(vehicles.find("V1")->current_vertex == "D");
    assert(vehicles.find("V1")->status == VehicleStatus::AVAILABLE);

    assert(vehicles.completeTrip("V1", "C") == false);

    cout << "Test 5 passed: Complete trip" << endl;

    // Test 6: Sorted vehicles
    vector<Vehicle*> all = vehicles.getAllDeterministic();

    assert(all.size() == 3);
    assert(all[0]->vehicle_id == "V1");
    assert(all[1]->vehicle_id == "V2");
    assert(all[2]->vehicle_id == "V3");

    cout << "Test 6 passed: Sorted vehicles" << endl;

    // Test 7: Remove vehicles
    assert(vehicles.remove("V2") == true);
    assert(vehicles.find("V2") == nullptr);

    assert(vehicles.remove("V3") == true);
    assert(vehicles.remove("V1") == true);

    assert(vehicles.find("V1") == nullptr);
    assert(vehicles.remove("V1") == false);

    cout << "Test 7 passed: Remove vehicles" << endl;

    cout << "All Vehicle List tests passed!" << endl;

    return 0;
}
