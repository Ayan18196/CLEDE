#pragma once
#include "models.hpp"

// FIFO queue of pending routine requests (singly linked list).
// The queue does NOT own the Request objects (the Dispatcher does);
// it only owns its own list nodes.
class RoutineQueue {
private:
    struct Node {
        Request* request;
        Node* next;
    };

    Node* head_;   // oldest request (next to leave)
    Node* tail_;   // newest request (last to leave)
    int count_;

public:
    RoutineQueue();
    ~RoutineQueue();

    // Copying would make two queues delete the same nodes, so we forbid it.
    RoutineQueue(const RoutineQueue&) = delete;
    RoutineQueue& operator=(const RoutineQueue&) = delete;

    void enqueue(Request* request);
    Request* dequeue();                  // nullptr if empty
    Request* front() const;              // nullptr if empty
    bool isEmpty() const;
    int size() const;
    Request* getAt(int index) const;     // 0 = front; nullptr if out of range
    bool removeById(const std::string& request_id);
};