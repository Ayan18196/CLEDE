#include "routine_queue.hpp"

RoutineQueue::RoutineQueue() {
    head_ = nullptr;
    tail_ = nullptr;
    count_ = 0;
}

RoutineQueue::~RoutineQueue() {
    // Free only the nodes; the Request objects belong to the Dispatcher.
    while (head_ != nullptr) {
        Node* temp = head_;
        head_ = head_->next;
        delete temp;
    }
}

void RoutineQueue::enqueue(Request* request) {
    if (request == nullptr) {
        return;
    }

    Node* newNode = new Node{request, nullptr};

    if (tail_ == nullptr) {
        // queue was empty, so the new node is both head and tail
        head_ = newNode;
        tail_ = newNode;
    }
    else {
        tail_->next = newNode;
        tail_ = newNode;
    }

    count_++;
}

Request* RoutineQueue::dequeue() {
    if (head_ == nullptr) {
        return nullptr;
    }

    Node* temp = head_;
    Request* request = temp->request;

    head_ = head_->next;
    if (head_ == nullptr) {
        // we removed the last node, so tail must not dangle
        tail_ = nullptr;
    }

    delete temp;
    count_--;
    return request;
}

Request* RoutineQueue::front() const {
    if (head_ == nullptr) {
        return nullptr;
    }
    return head_->request;
}

bool RoutineQueue::isEmpty() const {
    return head_ == nullptr;
}

int RoutineQueue::size() const {
    return count_;
}

Request* RoutineQueue::getAt(int index) const {
    if (index < 0) {
        return nullptr;
    }

    Node* current = head_;
    int position = 0;

    while (current != nullptr) {
        if (position == index) {
            return current->request;
        }
        current = current->next;
        position++;
    }

    return nullptr;
}

bool RoutineQueue::removeById(const std::string& request_id) {
    Node* current = head_;
    Node* previous = nullptr;

    while (current != nullptr) {
        if (current->request->request_id == request_id) {
            // Unlink just this node; everyone else keeps their relative order.
            if (previous == nullptr) {
                head_ = current->next;
            }
            else {
                previous->next = current->next;
            }

            // If we removed the last node, tail moves back one step.
            if (current == tail_) {
                tail_ = previous;
            }

            delete current;
            count_--;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}