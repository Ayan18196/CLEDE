#include <cassert>
#include <iostream>
#include <sstream>
#include "../src/audit_log.hpp"

int main() {
    AuditLog log;

    // 1. Empty log checks
    assert(log.isEmpty());
    assert(log.size() == 0);
    assert(log.first() == nullptr);
    assert(log.last() == nullptr);
    assert(log.getAt(0) == nullptr);
    assert(log.getAt(-1) == nullptr);

    std::ostringstream emptyOut;
    log.print(emptyOut);
    assert(emptyOut.str().empty());
    log.printReverse(emptyOut);
    assert(emptyOut.str().empty());

    // 2. Single entry behavior (first == last, prev == nullptr, next == nullptr)
    log.append(1, "ADD_VERTEX", AuditStatus::OK, "added vertex A");
    assert(!log.isEmpty());
    assert(log.size() == 1);
    assert(log.first() != nullptr);
    assert(log.last() != nullptr);
    assert(log.first() == log.last());
    assert(log.first()->event_id == 1);
    assert(log.first()->command_name == "ADD_VERTEX");
    assert(log.first()->status == AuditStatus::OK);
    assert(log.first()->detail == "added vertex A");
    assert(AuditLog::format(*log.first()) == "[1] ADD_VERTEX OK: added vertex A");

    // 3. Multiple entries (both OK and ERROR) and index lookup
    log.append(2, "ADD_EDGE", AuditStatus::OK, "added edge A-B weight 2");
    log.append(3, "ADD_EDGE", AuditStatus::ERROR, "negative weight");
    log.append(4, "DISPATCH", AuditStatus::OK, "assigned E1 to V1");

    assert(log.size() == 4);
    assert(log.first()->event_id == 1);
    assert(log.last()->event_id == 4);

    assert(log.getAt(0) != nullptr && log.getAt(0)->event_id == 1);
    assert(log.getAt(1) != nullptr && log.getAt(1)->event_id == 2);
    assert(log.getAt(2) != nullptr && log.getAt(2)->event_id == 3);
    assert(log.getAt(3) != nullptr && log.getAt(3)->event_id == 4);
    assert(log.getAt(4) == nullptr);

    // 4. Forward (oldest -> newest) and reverse (newest -> oldest) traversal
    std::ostringstream forwardOut;
    log.print(forwardOut);
    std::string expectedForward =
        "[1] ADD_VERTEX OK: added vertex A\n"
        "[2] ADD_EDGE OK: added edge A-B weight 2\n"
        "[3] ADD_EDGE ERROR: negative weight\n"
        "[4] DISPATCH OK: assigned E1 to V1\n";
    assert(forwardOut.str() == expectedForward);

    std::ostringstream reverseOut;
    log.printReverse(reverseOut);
    std::string expectedReverse =
        "[4] DISPATCH OK: assigned E1 to V1\n"
        "[3] ADD_EDGE ERROR: negative weight\n"
        "[2] ADD_EDGE OK: added edge A-B weight 2\n"
        "[1] ADD_VERTEX OK: added vertex A\n";
    assert(reverseOut.str() == expectedReverse);

    std::cout << "All AuditLog tests passed!\n";
    return 0;
}