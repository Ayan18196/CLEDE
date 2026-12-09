// CLEDE command-line front end.
// Reads one command per line from standard input until EOF. Blank lines and
// lines starting with '#' are ignored. Every other line is one "event": it
// gets an event id, is written to the audit log (even if it fails), and
// prints one status line like:   [3] ADD_VERTEX OK: added vertex A
#include "models.hpp"
#include "campus_graph.hpp"
#include "vehicle_list.hpp"
#include "package_bst.hpp"
#include "dispatcher.hpp"
#include "service_windows.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Everything the commands need, bundled together.
struct System {
    CampusGraph graph;
    VehicleList vehicles;
    PackageBST packages;
    std::vector<Package> package_list;   // sorted copy of package ids, only for SHOW_PACKAGES
                                         // (the BST has no way to list its contents)
    ServiceWindowPlanner windows;        // bonus B-4
    Dispatcher dispatcher;

    // dispatcher is declared last so graph/vehicles/packages exist before it is built
    System() : dispatcher(graph, vehicles, packages) {}
};

// What a command hands back to the main loop.
struct Reply {
    bool ok = true;
    std::string message;
    std::string body;   // extra lines printed after the status line (SHOW_* commands)
};

// ---------- parsing helpers ----------

static std::vector<std::string> splitTokens(const std::string& line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;

    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

// Safe integer parsing: no exceptions, no overflow (at most 9 digits).
static bool parseInt(const std::string& text, int& value) {
    size_t pos = 0;
    bool negative = false;

    if (!text.empty() && text[0] == '-') {
        negative = true;
        pos = 1;
    }
    if (pos >= text.size() || text.size() - pos > 9) {
        return false;
    }

    int result = 0;
    for (; pos < text.size(); pos++) {
        if (text[pos] < '0' || text[pos] > '9') {
            return false;
        }
        result = result * 10 + (text[pos] - '0');
    }

    value = negative ? -result : result;
    return true;
}

// Checks the argument count. Fills in an error reply and returns false if wrong.
static bool checkArgs(const std::vector<std::string>& t, size_t expected,
                      const std::string& usage, Reply& reply) {
    if (t.size() != expected + 1) {
        reply.ok = false;
        reply.message = (t.size() < expected + 1 ? "missing arguments" : "too many arguments");
        reply.message += ", usage: " + usage;
        return false;
    }
    return true;
}

static std::string pathToText(const std::vector<std::string>& path) {
    std::string text;
    for (size_t i = 0; i < path.size(); i++) {
        if (i > 0) {
            text += "-";
        }
        text += path[i];
    }
    return text;
}

// ---------- map / package / vehicle commands ----------

static void cmdAddVertex(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 1, "ADD_VERTEX <vertex_id>", r)) return;

    if (s.graph.addVertex(t[1])) {
        r.message = "added vertex " + t[1];
    }
    else {
        r.ok = false;
        r.message = "vertex " + t[1] + " already exists";
    }
}

static void cmdAddEdge(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 3, "ADD_EDGE <u> <v> <weight>", r)) return;

    int weight = 0;
    if (!parseInt(t[3], weight)) {
        r.ok = false;
        r.message = "weight must be a whole number";
        return;
    }
    if (weight < 0) {
        r.ok = false;
        r.message = "weight must not be negative";
        return;
    }
    if (t[1] == t[2]) {
        r.ok = false;
        r.message = "an edge needs two different vertices";
        return;
    }

    // Convention we chose: ADD_EDGE creates missing vertices automatically.
    // All checks above passed first, so a rejected edge never creates vertices.
    s.graph.addVertex(t[1]);   // returns false if it already exists, which is fine
    s.graph.addVertex(t[2]);

    if (s.graph.addEdge(t[1], t[2], weight)) {
        r.message = "added road " + t[1] + "-" + t[2] + " weight " + std::to_string(weight);
    }
    else {
        r.ok = false;
        r.message = "road " + t[1] + "-" + t[2] + " already exists";
    }
}

static void cmdCloseEdge(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 2, "CLOSE_EDGE <u> <v>", r)) return;

    if (s.graph.closeEdge(t[1], t[2])) {
        r.message = "closed road " + t[1] + "-" + t[2];
    } else {
        r.ok = false;
        r.message = "road does not exist or is already closed";
    }
}

static void cmdOpenEdge(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 2, "OPEN_EDGE <u> <v>", r)) return;

    if (s.graph.openEdge(t[1], t[2])) {
        r.message = "reopened road " + t[1] + "-" + t[2];
    } else {
        r.ok = false;
        r.message = "road does not exist or is not closed";
    }
}

static void cmdAddPackage(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 2, "ADD_PACKAGE <pkg_id> <dest>", r)) return;

    if (!s.graph.hasVertex(t[2])) {
        r.ok = false;
        r.message = "destination " + t[2] + " does not exist";
        return;
    }

    Package pkg;
    pkg.package_id = t[1];
    pkg.destination = t[2];

    if (!s.packages.insert(pkg)) {
        r.ok = false;
        r.message = "package " + t[1] + " already exists";
        return;
    }

    // Keep our display list sorted by package id.
    int pos = 0;
    while (pos < static_cast<int>(s.package_list.size()) &&
           s.package_list[pos].package_id < pkg.package_id) {
        pos++;
    }
    s.package_list.insert(s.package_list.begin() + pos, pkg);

    r.message = "added package " + t[1] + " destination " + t[2];
}

static void cmdDelPackage(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 1, "DEL_PACKAGE <pkg_id>", r)) return;

    if (!s.packages.exists(t[1])) {
        r.ok = false;
        r.message = "package " + t[1] + " does not exist";
        return;
    }
    if (s.dispatcher.isPackageReferencedActive(t[1])) {
        r.ok = false;
        r.message = "package " + t[1] + " is used by a PENDING or ASSIGNED request";
        return;
    }

    s.packages.remove(t[1]);

    for (size_t i = 0; i < s.package_list.size(); i++) {
        if (s.package_list[i].package_id == t[1]) {
            s.package_list.erase(s.package_list.begin() + static_cast<int>(i));
            break;
        }
    }
    r.message = "deleted package " + t[1];
}

static void cmdAddVehicle(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 3, "ADD_VEHICLE <veh_id> <start_vertex> <R|E|RE>", r)) return;

    if (!s.graph.hasVertex(t[2])) {
        r.ok = false;
        r.message = "start vertex " + t[2] + " does not exist";
        return;
    }
    if (t[3] != "R" && t[3] != "E" && t[3] != "RE") {
        r.ok = false;
        r.message = "capability must be R, E or RE";
        return;
    }

    Vehicle v;
    v.vehicle_id = t[1];
    v.current_vertex = t[2];
    v.can_routine = (t[3] == "R" || t[3] == "RE");
    v.can_emergency = (t[3] == "E" || t[3] == "RE");
    v.status = VehicleStatus::AVAILABLE;

    if (s.vehicles.insert(v)) {
        r.message = "added vehicle " + t[1] + " at " + t[2] + " (" + t[3] + ")";
    }
    else {
        r.ok = false;
        r.message = "vehicle " + t[1] + " already exists";
    }
}

static void cmdDelVehicle(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 1, "DEL_VEHICLE <veh_id>", r)) return;

    Vehicle* v = s.vehicles.find(t[1]);
    if (v == nullptr) {
        r.ok = false;
        r.message = "vehicle " + t[1] + " does not exist";
        return;
    }
    if (v->status == VehicleStatus::BUSY) {
        r.ok = false;
        r.message = "vehicle " + t[1] + " is BUSY and cannot be deleted";
        return;
    }

    s.vehicles.remove(t[1]);
    r.message = "deleted vehicle " + t[1];
}

// ---------- request commands (all the real work is in Dispatcher) ----------

static void cmdAddRoutine(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 2, "ADD_ROUTINE <req_id> <pkg_id>", r)) return;
    r.ok = s.dispatcher.addRoutine(t[1], t[2], r.message);
}

static void cmdAddEmergency(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 3, "ADD_EMERGENCY <req_id> <dest> <1..5>", r)) return;

    int urgency = 0;
    if (!parseInt(t[3], urgency)) {
        r.ok = false;
        r.message = "urgency must be a whole number from 1 to 5";
        return;
    }
    r.ok = s.dispatcher.addEmergency(t[1], t[2], urgency, r.message);
}

static void cmdDispatch(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 0, "DISPATCH", r)) return;
    r.ok = s.dispatcher.dispatch(r.message);
}

static void cmdComplete(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 1, "COMPLETE <req_id>", r)) return;
    r.ok = s.dispatcher.complete(t[1], r.message);
}

static void cmdCancel(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 1, "CANCEL <req_id>", r)) return;
    r.ok = s.dispatcher.cancel(t[1], r.message);
}

// ---------- SHOW commands ----------

static void cmdShowRoute(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 2, "SHOW_ROUTE <u> <v>", r)) return;

    if (!s.graph.hasVertex(t[1]) || !s.graph.hasVertex(t[2])) {
        r.ok = false;
        r.message = "unknown vertex (" + t[1] + " or " + t[2] + ")";
        return;
    }

    RouteResult route = s.graph.shortestPath(t[1], t[2]);
    if (route.reachable) {
        r.message = "route " + t[1] + " to " + t[2] + ": " + pathToText(route.path) +
                    " (cost " + std::to_string(route.total_cost) + ")";
    }
    else {
        r.message = "route " + t[1] + " to " + t[2] + ": UNREACHABLE";
    }
}

static void cmdShowRequests(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 0, "SHOW_REQUESTS", r)) return;

    std::ostringstream out;
    s.dispatcher.showRequests(out);
    r.body = out.str();
    r.message = "listed requests";
}

static void cmdShowVehicles(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 0, "SHOW_VEHICLES", r)) return;

    std::vector<Vehicle*> all = s.vehicles.getAllDeterministic();
    std::ostringstream out;

    if (all.empty()) {
        out << "(no vehicles)\n";
    }
    for (size_t i = 0; i < all.size(); i++) {
        const Vehicle* v = all[i];
        std::string caps;
        if (v->can_routine) caps += "R";
        if (v->can_emergency) caps += "E";

        out << v->vehicle_id << " at=" << v->current_vertex << " caps=" << caps
            << " status=" << (v->status == VehicleStatus::AVAILABLE ? "AVAILABLE" : "BUSY")
            << "\n";
    }

    r.body = out.str();
    r.message = "listed vehicles";
}

static void cmdShowPackages(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 0, "SHOW_PACKAGES", r)) return;

    std::ostringstream out;
    if (s.package_list.empty()) {
        out << "(no packages)\n";
    }
    for (size_t i = 0; i < s.package_list.size(); i++) {
        const Package& p = s.package_list[i];
        out << p.package_id << " dest=" << p.destination << " in_use="
            << (s.dispatcher.isPackageReferencedActive(p.package_id) ? "yes" : "no") << "\n";
    }

    r.body = out.str();
    r.message = "listed packages";
}

static void cmdShowLog(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 0, "SHOW_LOG", r)) return;

    // The body is built before this command's own entry is added,
    // so it shows the events that happened before SHOW_LOG.
    std::ostringstream out;
    if (s.dispatcher.getLog().isEmpty()) {
        out << "(log is empty)\n";
    }
    else {
        s.dispatcher.getLog().print(out);
    }

    r.body = out.str();
    r.message = "listed audit log";
}

// ---------- bonus B-4: service windows ----------

static void cmdAddWindow(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 4, "ADD_WINDOW <veh_id> <window_id> <start> <end>", r)) return;

    if (s.vehicles.find(t[1]) == nullptr) {
        r.ok = false;
        r.message = "vehicle " + t[1] + " does not exist";
        return;
    }

    int start = 0;
    int end = 0;
    if (!parseInt(t[3], start) || !parseInt(t[4], end)) {
        r.ok = false;
        r.message = "start and end must be whole numbers";
        return;
    }
    r.ok = s.windows.addWindow(t[1], t[2], start, end, r.message);
}

static void cmdShowWindows(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 0, "SHOW_WINDOWS", r)) return;

    std::ostringstream out;
    if (s.windows.size() == 0) {
        out << "(no windows)\n";
    }
    for (int i = 0; i < s.windows.size(); i++) {
        const ServiceWindow& w = s.windows.getAt(i);
        out << w.vehicle_id << " " << w.window_id << " [" << w.start << "," << w.end << ")\n";
    }
    r.body = out.str();
    r.message = "listed windows";
}

static void cmdPlanWindows(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 1, "PLAN_WINDOWS <veh_id>", r)) return;

    if (s.vehicles.find(t[1]) == nullptr) {
        r.ok = false;
        r.message = "vehicle " + t[1] + " does not exist";
        return;
    }
    if (s.windows.countFor(t[1]) == 0) {
        r.ok = false;
        r.message = "vehicle " + t[1] + " has no windows to plan";
        return;
    }

    std::vector<ServiceWindow> chosen = s.windows.planMaxWindows(t[1]);
    std::ostringstream out;
    for (size_t i = 0; i < chosen.size(); i++) {
        out << chosen[i].window_id << " [" << chosen[i].start << ","
            << chosen[i].end << ")\n";
    }
    r.body = out.str();
    r.message = t[1] + ": selected " + std::to_string(chosen.size()) + " of " +
                std::to_string(s.windows.countFor(t[1])) + " windows";
}

static void cmdClearWindows(System& s, const std::vector<std::string>& t, Reply& r) {
    if (!checkArgs(t, 0, "CLEAR_WINDOWS", r)) return;
    s.windows.clear();
    r.message = "cleared all windows";
}

// ---------- one line of input ----------

static void processLine(System& s, const std::string& line) {
    std::vector<std::string> t = splitTokens(line);

    if (t.empty() || t[0][0] == '#') {
        return;   // blank line or comment: not a command, no event id used
    }

    const std::string& name = t[0];
    Reply reply;

    if (name == "ADD_VERTEX")          cmdAddVertex(s, t, reply);
    else if (name == "ADD_EDGE")       cmdAddEdge(s, t, reply);
    else if (name == "CLOSE_EDGE")     cmdCloseEdge(s, t, reply);
    else if (name == "OPEN_EDGE")      cmdOpenEdge(s, t, reply);
    else if (name == "ADD_PACKAGE")    cmdAddPackage(s, t, reply);
    else if (name == "DEL_PACKAGE")    cmdDelPackage(s, t, reply);
    else if (name == "ADD_VEHICLE")    cmdAddVehicle(s, t, reply);
    else if (name == "DEL_VEHICLE")    cmdDelVehicle(s, t, reply);
    else if (name == "ADD_ROUTINE")    cmdAddRoutine(s, t, reply);
    else if (name == "ADD_EMERGENCY")  cmdAddEmergency(s, t, reply);
    else if (name == "DISPATCH")       cmdDispatch(s, t, reply);
    else if (name == "COMPLETE")       cmdComplete(s, t, reply);
    else if (name == "CANCEL")         cmdCancel(s, t, reply);
    else if (name == "SHOW_ROUTE")     cmdShowRoute(s, t, reply);
    else if (name == "SHOW_REQUESTS")  cmdShowRequests(s, t, reply);
    else if (name == "SHOW_VEHICLES")  cmdShowVehicles(s, t, reply);
    else if (name == "SHOW_PACKAGES")  cmdShowPackages(s, t, reply);
    else if (name == "SHOW_LOG")       cmdShowLog(s, t, reply);
    else if (name == "ADD_WINDOW")     cmdAddWindow(s, t, reply);
    else if (name == "SHOW_WINDOWS")   cmdShowWindows(s, t, reply);
    else if (name == "PLAN_WINDOWS")   cmdPlanWindows(s, t, reply);
    else if (name == "CLEAR_WINDOWS")  cmdClearWindows(s, t, reply);
    else {
        reply.ok = false;
        reply.message = "unknown command";
    }

    // Every command (good or bad) gets an event id and an audit entry.
    s.dispatcher.record(name, reply.ok ? AuditStatus::OK : AuditStatus::ERROR, reply.message);
    std::cout << AuditLog::format(*s.dispatcher.getLog().last()) << "\n";
    std::cout << reply.body;
}

int main() {
    System system;
    std::string line;

    while (std::getline(std::cin, line)) {
        try {
            processLine(system, line);
        }
        catch (const std::exception& e) {
            // Last-resort safety net so one bad line can never kill the program.
            std::cout << "INTERNAL ERROR: " << e.what() << "\n";
        }
    }

    return 0;
}