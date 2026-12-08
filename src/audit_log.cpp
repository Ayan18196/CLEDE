#include "audit_log.hpp"

AuditLog::AuditLog() {
    head_ = nullptr;
    tail_ = nullptr;
    count_ = 0;
}

AuditLog::~AuditLog() {
    while (head_ != nullptr) {
        Node* temp = head_;
        head_ = head_->next;
        delete temp;
    }
}

void AuditLog::append(int event_id, const std::string& command_name,
                      AuditStatus status, const std::string& detail) {
    AuditEntry entry;
    entry.event_id = event_id;
    entry.command_name = command_name;
    entry.status = status;
    entry.detail = detail;

    Node* newNode = new Node{entry, tail_, nullptr};

    if (tail_ == nullptr) {
        head_ = newNode;      // first entry ever
    }
    else {
        tail_->next = newNode;
    }

    tail_ = newNode;
    count_++;
}

int AuditLog::size() const {
    return count_;
}

bool AuditLog::isEmpty() const {
    return head_ == nullptr;
}

const AuditEntry* AuditLog::first() const {
    if (head_ == nullptr) {
        return nullptr;
    }
    return &head_->entry;
}

const AuditEntry* AuditLog::last() const {
    if (tail_ == nullptr) {
        return nullptr;
    }
    return &tail_->entry;
}

const AuditEntry* AuditLog::getAt(int index) const {
    if (index < 0) {
        return nullptr;
    }

    Node* current = head_;
    int position = 0;

    while (current != nullptr) {
        if (position == index) {
            return &current->entry;
        }
        current = current->next;
        position++;
    }

    return nullptr;
}

std::string AuditLog::format(const AuditEntry& entry) {
    std::string text = "[" + std::to_string(entry.event_id) + "] ";
    text += entry.command_name;
    text += (entry.status == AuditStatus::OK) ? " OK" : " ERROR";
    text += ": " + entry.detail;
    return text;
}

void AuditLog::print(std::ostream& out) const {
    Node* current = head_;

    while (current != nullptr) {
        out << format(current->entry) << "\n";
        current = current->next;
    }
}

void AuditLog::printReverse(std::ostream& out) const {
    Node* current = tail_;

    while (current != nullptr) {
        out << format(current->entry) << "\n";
        current = current->prev;
    }
}