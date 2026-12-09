#include "dispatcher.hpp"

Dispatcher::Dispatcher(CampusGraph& graph, VehicleList& vehicles, PackageBST& packages)
    : graph_(graph), vehicles_(vehicles), packages_(packages) {
    next_arrival_seq_ = 1;
    next_event_id_ = 1;
}

Dispatcher::~Dispatcher() {
    // We are the only owner of the requests. The queue and heap just point at
    // them, so we delete each request exactly once, here.
    for (size_t i = 0; i < requests_.size(); i++) {
        delete requests_[i];
    }
}

// ---------- small helpers ----------

Request* Dispatcher::findRequest(const std::string& request_id) const {
    for (size_t i = 0; i < requests_.size(); i++) {
        if (requests_[i]->request_id == request_id) {
            return requests_[i];
        }
    }
    return nullptr;
}

const Request* Dispatcher::getRequest(const std::string& request_id) const {
    return findRequest(request_id);
}

std::string Dispatcher::pathToString(const std::vector<std::string>& path) {
    std::string text;
    for (size_t i = 0; i < path.size(); i++) {
        if (i > 0) {
            text += "-";
        }
        text += path[i];
    }
    return text;
}

std::string Dispatcher::statusToString(RequestStatus status) {
    switch (status) {
        case RequestStatus::PENDING:   return "PENDING";
        case RequestStatus::ASSIGNED:  return "ASSIGNED";
        case RequestStatus::COMPLETED: return "COMPLETED";
        case RequestStatus::CANCELLED: return "CANCELLED";
    }
    return "UNKNOWN";
}

// Pick the best vehicle for one request, or nullptr if nobody can serve it.
// A vehicle is eligible if it is AVAILABLE, has the right capability, and has
// a reachable route to the destination. Cheapest route wins; an exact cost
// tie goes to the smaller vehicle_id.
Vehicle* Dispatcher::findBestVehicle(const Request& request, RouteResult& best_route) const {
    Vehicle* best = nullptr;
    std::vector<Vehicle*> all = vehicles_.getAllDeterministic();

    for (size_t i = 0; i < all.size(); i++) {
        Vehicle* v = all[i];

        if (v->status != VehicleStatus::AVAILABLE) {
            continue;
        }
        if (request.type == RequestType::EMERGENCY && !v->can_emergency) {
            continue;
        }
        if (request.type == RequestType::ROUTINE && !v->can_routine) {
            continue;
        }

        RouteResult route = graph_.shortestPath(v->current_vertex, request.destination);
        if (!route.reachable) {
            continue;
        }

        bool better = false;
        if (best == nullptr) {
            better = true;
        }
        else if (route.total_cost < best_route.total_cost) {
            better = true;
        }
        else if (route.total_cost == best_route.total_cost &&
                 v->vehicle_id < best->vehicle_id) {
            better = true;
        }

        if (better) {
            best = v;
            best_route = route;
        }
    }

    return best;
}

// ---------- creating requests ----------

bool Dispatcher::addRoutine(const std::string& request_id, const std::string& package_id,
                            std::string& message) {
    if (findRequest(request_id) != nullptr) {
        message = "request id " + request_id + " already exists";
        return false;
    }
    if (!packages_.exists(package_id)) {
        message = "package " + package_id + " does not exist";
        return false;
    }
    // One active request per package (keeps DEL_PACKAGE protection simple).
    if (isPackageReferencedActive(package_id)) {
        message = "package " + package_id + " is already used by an active request";
        return false;
    }

    Request* request = new Request();
    request->request_id = request_id;
    request->type = RequestType::ROUTINE;
    request->package_id = package_id;
    request->destination = packages_.getDestination(package_id);   // inherits the package's destination
    request->urgency = 0;
    request->arrival_seq = next_arrival_seq_;
    request->status = RequestStatus::PENDING;

    next_arrival_seq_++;            // only bumped now that creation succeeded
    requests_.push_back(request);   // Dispatcher owns it
    routines_.enqueue(request);     // queue just points to it

    message = "routine request " + request_id + " created (package " + package_id +
              ", destination " + request->destination +
              ", arrival_seq " + std::to_string(request->arrival_seq) + ")";
    return true;
}

bool Dispatcher::addEmergency(const std::string& request_id, const std::string& destination,
                              int urgency, std::string& message) {
    if (findRequest(request_id) != nullptr) {
        message = "request id " + request_id + " already exists";
        return false;
    }
    if (!graph_.hasVertex(destination)) {
        message = "destination " + destination + " does not exist";
        return false;
    }
    if (urgency < 1 || urgency > 5) {
        message = "urgency must be between 1 and 5";
        return false;
    }

    Request* request = new Request();
    request->request_id = request_id;
    request->type = RequestType::EMERGENCY;
    request->destination = destination;
    request->package_id = "";
    request->urgency = urgency;
    request->arrival_seq = next_arrival_seq_;
    request->status = RequestStatus::PENDING;

    next_arrival_seq_++;
    requests_.push_back(request);
    emergencies_.insert(request);

    message = "emergency request " + request_id + " created (destination " + destination +
              ", urgency " + std::to_string(urgency) +
              ", arrival_seq " + std::to_string(request->arrival_seq) + ")";
    return true;
}

// ---------- DISPATCH ----------

bool Dispatcher::dispatch(std::string& message) {
    if (emergencies_.isEmpty() && routines_.isEmpty()) {
        message = "no pending requests";
        return false;
    }

    Request* chosen = nullptr;
    Vehicle* vehicle = nullptr;
    RouteResult route;

    // Step 1: look through emergencies from most to least important.
    // We pop each one; if nobody can serve it we park it in `skipped` and try
    // the next. We must NOT stop at the first one, because an unreachable top
    // emergency should not block everything behind it.
    std::vector<Request*> skipped;

    while (!emergencies_.isEmpty()) {
        Request* top = emergencies_.extractMax();
        RouteResult top_route;
        Vehicle* v = findBestVehicle(*top, top_route);

        if (v != nullptr) {
            chosen = top;
            vehicle = v;
            route = top_route;
            break;
        }
        skipped.push_back(top);
    }

    // Put the skipped ones back. Priority depends only on (urgency, arrival_seq),
    // which never changed, so the heap rebuilds the exact same priority order.
    for (size_t i = 0; i < skipped.size(); i++) {
        emergencies_.insert(skipped[i]);
    }

    // Step 2: no emergency could be served, so scan routines in arrival order.
    // We only LOOK at them (getAt) and never remove skipped ones, so their
    // order in the queue cannot change.
    if (chosen == nullptr) {
        for (int i = 0; i < routines_.size(); i++) {
            Request* candidate = routines_.getAt(i);
            RouteResult candidate_route;
            Vehicle* v = findBestVehicle(*candidate, candidate_route);

            if (v != nullptr) {
                chosen = candidate;
                vehicle = v;
                route = candidate_route;
                routines_.removeById(candidate->request_id);   // only the chosen one leaves
                break;
            }
        }
    }

    if (chosen == nullptr) {
        message = "no serviceable request (" + std::to_string(emergencies_.size()) +
                  " emergency and " + std::to_string(routines_.size()) +
                  " routine pending, none has an available capable vehicle with a reachable route)";
        return false;
    }

    // Assign. The vehicle stays at its current vertex until COMPLETE.
    chosen->status = RequestStatus::ASSIGNED;
    chosen->assigned_vehicle_id = vehicle->vehicle_id;
    vehicles_.setBusy(vehicle->vehicle_id);

    message = chosen->request_id + " assigned to " + vehicle->vehicle_id +
              " (cost " + std::to_string(route.total_cost) +
              ", route " + pathToString(route.path) + ")";
    return true;
}

// ---------- COMPLETE / CANCEL ----------

bool Dispatcher::complete(const std::string& request_id, std::string& message) {
    Request* request = findRequest(request_id);

    if (request == nullptr) {
        message = "request " + request_id + " does not exist";
        return false;
    }
    if (request->status != RequestStatus::ASSIGNED) {
        message = "request " + request_id + " is " + statusToString(request->status) +
                  ", only ASSIGNED requests can be completed";
        return false;
    }

    // Move the vehicle first; only mark the request done if that worked.
    if (!vehicles_.completeTrip(request->assigned_vehicle_id, request->destination)) {
        message = "could not free vehicle " + request->assigned_vehicle_id;
        return false;
    }

    request->status = RequestStatus::COMPLETED;
    message = request_id + " completed, " + request->assigned_vehicle_id +
              " is now AVAILABLE at " + request->destination;
    return true;
}

bool Dispatcher::cancel(const std::string& request_id, std::string& message) {
    Request* request = findRequest(request_id);

    if (request == nullptr) {
        message = "request " + request_id + " does not exist";
        return false;
    }
    if (request->status != RequestStatus::PENDING) {
        message = "request " + request_id + " is " + statusToString(request->status) +
                  ", only PENDING requests can be cancelled";
        return false;
    }

    // Take it out of whichever structure holds it, then mark it cancelled.
    bool removed = false;
    if (request->type == RequestType::ROUTINE) {
        removed = routines_.removeById(request_id);
    }
    else {
        removed = emergencies_.removeById(request_id);
    }

    if (!removed) {
        message = "internal error: " + request_id + " was PENDING but not queued";
        return false;
    }

    request->status = RequestStatus::CANCELLED;
    message = "request " + request_id + " cancelled";
    return true;
}

// ---------- queries ----------

bool Dispatcher::isPackageReferencedActive(const std::string& package_id) const {
    for (size_t i = 0; i < requests_.size(); i++) {
        const Request* r = requests_[i];
        if (r->package_id == package_id &&
            (r->status == RequestStatus::PENDING || r->status == RequestStatus::ASSIGNED)) {
            return true;
        }
    }
    return false;
}

int Dispatcher::pendingRoutineCount() const {
    return routines_.size();
}

int Dispatcher::pendingEmergencyCount() const {
    return emergencies_.size();
}

int Dispatcher::getNextArrivalSeq() const {
    return next_arrival_seq_;
}

int Dispatcher::getNextEventId() const {
    return next_event_id_;
}

// ---------- audit log ----------

int Dispatcher::record(const std::string& command_name, AuditStatus status,
                       const std::string& detail) {
    int id = next_event_id_;
    log_.append(id, command_name, status, detail);
    next_event_id_++;
    return id;
}

const AuditLog& Dispatcher::getLog() const {
    return log_;
}

void Dispatcher::showRequests(std::ostream& out) const {
    if (requests_.empty()) {
        out << "(no requests)\n";
        return;
    }

    for (size_t i = 0; i < requests_.size(); i++) {
        const Request* r = requests_[i];

        out << r->request_id << " ";
        out << (r->type == RequestType::ROUTINE ? "ROUTINE" : "EMERGENCY") << " ";
        out << statusToString(r->status) << " seq=" << r->arrival_seq;
        out << " dest=" << r->destination;

        if (r->type == RequestType::ROUTINE) {
            out << " package=" << r->package_id;
        }
        else {
            out << " urgency=" << r->urgency;
        }

        out << " vehicle=" << (r->assigned_vehicle_id.empty() ? "-" : r->assigned_vehicle_id);
        out << "\n";
    }
}