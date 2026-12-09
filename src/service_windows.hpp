#pragma once
#include <string>
#include <vector>

// Bonus B-4: greedy service windows.
//
// One vehicle has a list of candidate service windows. We want to serve as
// many windows as possible without any two of them overlapping. The classic
// greedy answer: sort by finish time (earliest first) and keep every window
// that starts at or after the finish of the last one we kept.
//
// Rules (also written in the README):
//  - A window is the half-open range [start, end) with 0 <= start < end.
//    So a window that ends at 5 and one that starts at 5 do NOT overlap.
//  - If two windows have the same finish time, the one that was added first
//    is looked at first (stable order).

struct ServiceWindow {
    std::string window_id;
    int start;
    int end;
};

class ServiceWindowPlanner {
private:
    std::vector<ServiceWindow> windows_;   // in the order they were added

    bool hasWindow(const std::string& window_id) const;

public:
    ServiceWindowPlanner();

    bool addWindow(const std::string& window_id, int start, int end,
                   std::string& message);
    void clear();
    int size() const;
    const ServiceWindow& getAt(int index) const;   // caller keeps 0 <= index < size()

    // Returns the chosen windows, ordered by finish time.
    std::vector<ServiceWindow> planMaxWindows() const;
};