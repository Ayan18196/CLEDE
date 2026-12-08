#pragma once
#include "models.hpp"
#include <iostream>
#include <string>

// Append-only doubly linked list of AuditEntry records.
// Entries are never edited or removed; everything is freed in the destructor.
class AuditLog {
private:
    struct Node {
        AuditEntry entry;
        Node* prev;
        Node* next;
    };

    Node* head_;   // oldest entry
    Node* tail_;   // newest entry (append goes here in O(1))
    int count_;

public:
    AuditLog();
    ~AuditLog();

    AuditLog(const AuditLog&) = delete;
    AuditLog& operator=(const AuditLog&) = delete;

    void append(int event_id, const std::string& command_name,
                AuditStatus status, const std::string& detail);

    int size() const;
    bool isEmpty() const;
    const AuditEntry* first() const;               // nullptr if empty
    const AuditEntry* last() const;                // nullptr if empty
    const AuditEntry* getAt(int index) const;      // 0 = oldest; nullptr if out of range

    void print(std::ostream& out) const;           // oldest -> newest
    void printReverse(std::ostream& out) const;    // newest -> oldest (uses prev links)

    // One-line text for an entry, e.g. "[3] ADD_VERTEX OK: added vertex A"
    static std::string format(const AuditEntry& entry);
};