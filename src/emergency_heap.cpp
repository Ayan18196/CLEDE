#include "emergency_heap.hpp"

EmergencyHeap::EmergencyHeap() {
}

int EmergencyHeap::count() const {
    return static_cast<int>(items_.size());
}

// "a is more important than b". arrival_seq is unique, so this is a strict
// total order and the heap never has to break a real tie.
bool EmergencyHeap::hasHigherPriority(const Request* a, const Request* b) {
    if (a->urgency != b->urgency) {
        return a->urgency > b->urgency;
    }
    return a->arrival_seq < b->arrival_seq;
}

void EmergencyHeap::swapItems(int i, int j) {
    Request* temp = items_[i];
    items_[i] = items_[j];
    items_[j] = temp;
}

// After adding at the bottom, move the item up while it beats its parent.
void EmergencyHeap::siftUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (hasHigherPriority(items_[index], items_[parent])) {
            swapItems(index, parent);
            index = parent;
        }
        else {
            break;
        }
    }
}

// After putting a new item at the root, push it down while a child beats it.
// We always compare against the BETTER child so the heap property holds.
void EmergencyHeap::siftDown(int index) {
    int n = count();

    while (true) {
        int left = 2 * index + 1;
        int right = left + 1;

        if (left >= n) {
            break;   // no children, done
        }

        int best = left;
        if (right < n && hasHigherPriority(items_[right], items_[left])) {
            best = right;
        }

        if (hasHigherPriority(items_[best], items_[index])) {
            swapItems(index, best);
            index = best;
        }
        else {
            break;
        }
    }
}

void EmergencyHeap::insert(Request* request) {
    if (request == nullptr) {
        return;
    }

    items_.push_back(request);
    siftUp(count() - 1);
}

Request* EmergencyHeap::extractMax() {
    if (items_.empty()) {
        return nullptr;
    }

    Request* top = items_[0];

    // Move the last item to the root, shrink, then fix the heap downward.
    items_[0] = items_[count() - 1];
    items_.pop_back();

    if (!items_.empty()) {
        siftDown(0);
    }

    return top;
}

Request* EmergencyHeap::peek() const {
    if (items_.empty()) {
        return nullptr;
    }
    return items_[0];
}

bool EmergencyHeap::isEmpty() const {
    return items_.empty();
}

int EmergencyHeap::size() const {
    return count();
}

bool EmergencyHeap::removeById(const std::string& request_id) {
    int n = count();

    for (int i = 0; i < n; i++) {
        if (items_[i]->request_id == request_id) {
            int last = n - 1;

            // Fill the hole with the last item.
            items_[i] = items_[last];
            items_.pop_back();

            // If we removed the last slot itself there is nothing to repair.
            if (i < last) {
                // The moved item may be bigger than its new parent (sift up)
                // or smaller than its new children (sift down). Only one of
                // these will actually move it, so calling both is safe.
                siftUp(i);
                siftDown(i);
            }
            return true;
        }
    }

    return false;
}