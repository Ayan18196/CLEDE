#include "service_windows.hpp"

ServiceWindowPlanner::ServiceWindowPlanner() {
}

bool ServiceWindowPlanner::hasWindow(const std::string& window_id) const {
    for (size_t i = 0; i < windows_.size(); i++) {
        if (windows_[i].window_id == window_id) {
            return true;
        }
    }
    return false;
}

bool ServiceWindowPlanner::addWindow(const std::string& vehicle_id, const std::string& window_id,
                                     int start, int end, std::string& message) {
    if (vehicle_id.empty() || window_id.empty()) {
        message = "vehicle id and window id must not be empty";
        return false;
    }
    if (start < 0) {
        message = "start must not be negative";
        return false;
    }
    if (end <= start) {
        message = "end must be greater than start";
        return false;
    }
    if (hasWindow(window_id)) {
        message = "window " + window_id + " already exists";
        return false;
    }

    ServiceWindow w;
    w.vehicle_id = vehicle_id;
    w.window_id = window_id;
    w.start = start;
    w.end = end;
    windows_.push_back(w);

    message = "added window " + window_id + " for " + vehicle_id + " [" +
              std::to_string(start) + "," + std::to_string(end) + ")";
    return true;
}

void ServiceWindowPlanner::clear() {
    windows_.clear();
}

int ServiceWindowPlanner::size() const {
    return static_cast<int>(windows_.size());
}

int ServiceWindowPlanner::countFor(const std::string& vehicle_id) const {
    int count = 0;
    for (size_t i = 0; i < windows_.size(); i++) {
        if (windows_[i].vehicle_id == vehicle_id) {
            count++;
        }
    }
    return count;
}

const ServiceWindow& ServiceWindowPlanner::getAt(int index) const {
    return windows_[index];
}

std::vector<ServiceWindow> ServiceWindowPlanner::planMaxWindows(const std::string& vehicle_id) const {
    // order = indexes (into windows_) of THIS vehicle's windows, in the order added.
    std::vector<int> order;
    for (int i = 0; i < size(); i++) {
        if (windows_[i].vehicle_id == vehicle_id) {
            order.push_back(i);
        }
    }
    int n = static_cast<int>(order.size());

    // Insertion sort by finish time. We only shift an item when its finish is
    // STRICTLY bigger, so equal finish times keep their original (added) order.
    for (int i = 1; i < n; i++) {
        int key = order[i];
        int j = i - 1;

        while (j >= 0 && windows_[order[j]].end > windows_[key].end) {
            order[j + 1] = order[j];
            j--;
        }
        order[j + 1] = key;
    }

    // Greedy pick: finishing earliest leaves the most room for later windows.
    std::vector<ServiceWindow> chosen;
    int last_end = 0;

    for (int k = 0; k < n; k++) {
        const ServiceWindow& w = windows_[order[k]];

        // start >= last_end: touching at the endpoint is allowed.
        if (chosen.empty() || w.start >= last_end) {
            chosen.push_back(w);
            last_end = w.end;
        }
    }

    return chosen;
}