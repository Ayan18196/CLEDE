#include <cassert>
#include <iostream>
#include "../src/emergency_heap.hpp"

int main() {
    EmergencyHeap heap;

    // 1. Empty heap checks
    assert(heap.isEmpty());
    assert(heap.size() == 0);
    assert(heap.peek() == nullptr);
    assert(heap.extractMax() == nullptr);
    assert(!heap.removeById("E1"));
    heap.insert(nullptr);
    assert(heap.isEmpty());

    // 2. Priority by urgency descending, then arrival_seq ascending on ties
    Request e1{"E1", RequestType::EMERGENCY, "D", 1, RequestStatus::PENDING, "", 3, ""};
    Request e2{"E2", RequestType::EMERGENCY, "B", 2, RequestStatus::PENDING, "", 5, ""};
    Request e3{"E3", RequestType::EMERGENCY, "C", 3, RequestStatus::PENDING, "", 5, ""};
    Request e4{"E4", RequestType::EMERGENCY, "A", 4, RequestStatus::PENDING, "", 1, ""};
    Request e5{"E5", RequestType::EMERGENCY, "D", 5, RequestStatus::PENDING, "", 3, ""};

    heap.insert(&e1);
    heap.insert(&e2);
    heap.insert(&e3);
    heap.insert(&e4);
    heap.insert(&e5);

    assert(!heap.isEmpty());
    assert(heap.size() == 5);

    // E2 (urg 5, seq 2) before E3 (urg 5, seq 3)
    assert(heap.peek() == &e2);
    assert(heap.extractMax() == &e2);
    assert(heap.extractMax() == &e3);

    // E1 (urg 3, seq 1) before E5 (urg 3, seq 5)
    assert(heap.extractMax() == &e1);

    // 3. Remove a specific item and check remaining count (e4 and e5 were left, e5 removed -> 1 left)
    assert(heap.removeById("E5"));
    assert(!heap.removeById("E5")); // already removed
    assert(heap.size() == 1);
    assert(heap.peek() == &e4);

    // 4. Insert more items, remove e4, and verify heap order stays intact
    Request high1{"H1", RequestType::EMERGENCY, "A", 10, RequestStatus::PENDING, "", 4, ""};
    Request mid1{"M1", RequestType::EMERGENCY, "B", 11, RequestStatus::PENDING, "", 2, ""};
    Request low1{"L1", RequestType::EMERGENCY, "C", 12, RequestStatus::PENDING, "", 1, ""};

    heap.insert(&high1);
    heap.insert(&mid1);
    heap.insert(&low1);

    // Removing e4 (urg 1) moves the last element into its spot and repairs the heap
    assert(heap.removeById("E4"));
    assert(!heap.removeById("E4")); // already removed
    assert(heap.peek() == &high1);

    // Removing high1 (urg 4) moves the last element into slot 0 -> siftDown
    assert(heap.removeById("H1"));
    assert(heap.peek() == &mid1);

    // Drain remaining items
    assert(heap.extractMax() == &mid1);
    assert(heap.extractMax() == &low1);
    assert(heap.isEmpty());
    assert(heap.size() == 0);

    std::cout << "All EmergencyHeap tests passed!\n";
    return 0;
}