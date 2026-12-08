#pragma once
#include "models.hpp"
#include <vector>

// Binary max-heap of pending emergency requests.
// Priority: higher urgency first; if urgency ties, lower arrival_seq first.
// Stores non-owning Request* (the Dispatcher owns the requests).
class EmergencyHeap {
private:
    std::vector<Request*> items_;   // heap stored in an array: children of i are 2i+1 and 2i+2

    int count() const;
    static bool hasHigherPriority(const Request* a, const Request* b);
    void swapItems(int i, int j);
    void siftUp(int index);
    void siftDown(int index);

public:
    EmergencyHeap();

    void insert(Request* request);
    Request* extractMax();               // nullptr if empty
    Request* peek() const;               // nullptr if empty
    bool isEmpty() const;
    int size() const;
    bool removeById(const std::string& request_id);
};