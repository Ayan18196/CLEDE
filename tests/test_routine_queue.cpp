#include <cassert>
#include <iostream>
#include "../src/routine_queue.hpp"

int main() {
    RoutineQueue q;

    // 1. Empty queue checks
    assert(q.isEmpty());
    assert(q.size() == 0);
    assert(q.front() == nullptr);
    assert(q.dequeue() == nullptr);
    assert(q.getAt(0) == nullptr);
    assert(!q.removeById("R1"));
    q.enqueue(nullptr);
    assert(q.isEmpty());

    // 2. FIFO order on enqueue / dequeue
    Request r1{"R1", RequestType::ROUTINE, "A", 1, RequestStatus::PENDING, "P1", 0, ""};
    Request r2{"R2", RequestType::ROUTINE, "B", 2, RequestStatus::PENDING, "P2", 0, ""};
    Request r3{"R3", RequestType::ROUTINE, "C", 3, RequestStatus::PENDING, "P3", 0, ""};

    q.enqueue(&r1);
    q.enqueue(&r2);
    q.enqueue(&r3);

    assert(!q.isEmpty());
    assert(q.size() == 3);
    assert(q.front() == &r1);
    assert(q.getAt(0) == &r1);
    assert(q.getAt(1) == &r2);
    assert(q.getAt(2) == &r3);
    assert(q.getAt(3) == nullptr);
    assert(q.getAt(-1) == nullptr);

    // 3. Remove middle element and check relative order
    assert(q.removeById("R2"));
    assert(!q.removeById("R2")); // already removed
    assert(q.size() == 2);
    assert(q.getAt(0) == &r1);
    assert(q.getAt(1) == &r3);

    // 4. Remove tail element, then enqueue again to verify tail_ wasn't corrupted
    assert(q.removeById("R3"));
    assert(q.size() == 1);
    Request r4{"R4", RequestType::ROUTINE, "D", 4, RequestStatus::PENDING, "P4", 0, ""};
    q.enqueue(&r4);
    assert(q.size() == 2);
    assert(q.dequeue() == &r1);
    assert(q.dequeue() == &r4);
    assert(q.isEmpty());
    assert(q.size() == 0);

    // 5. Remove head element when multiple items exist
    q.enqueue(&r1);
    q.enqueue(&r2);
    assert(q.removeById("R1"));
    assert(q.front() == &r2);
    assert(q.dequeue() == &r2);
    assert(q.isEmpty());

    std::cout << "All RoutineQueue tests passed!\n";
    return 0;
}