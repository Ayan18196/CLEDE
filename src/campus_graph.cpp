
#include "campus_graph.hpp"
#include <climits>

int CampusGraph::findIndex(const std::string& id) const {
    int n = static_cast<int>(vertices.size());

    for (int i = 0; i < n; i++) {
        if (vertices[i] == id) {
            return i;
        }
    }

    return -1;
}

bool CampusGraph::hasVertex(const std::string& id) const {
    return findIndex(id) != -1;
}

bool CampusGraph::addVertex(const std::string& id) {
    if (id.empty() || hasVertex(id)) {
        return false;
    }

    vertices.push_back(id);
    edges.push_back(std::vector<RoadEdge>());

    for (std::vector<bool>& row : closedRoads) {
        row.push_back(false);
    }

    closedRoads.push_back(std::vector<bool>(vertices.size(), false));

    return true;
}

bool CampusGraph::addEdge(const std::string& from, const std::string& to, int weight) {
    int a = findIndex(from);
    int b = findIndex(to);

    if (a == -1 || b == -1 || weight < 0 || a == b) {
        return false;
    }

    for (const RoadEdge& edge : edges[a]) {
        if (edge.to_vertex == to) {
            return false;
        }
    }

    edges[a].push_back(RoadEdge{to, weight});
    edges[b].push_back(RoadEdge{from, weight});

    return true;
}

RouteResult CampusGraph::shortestPath(const std::string& from, const std::string& to) const {
    RouteResult result;

    int start = findIndex(from);
    int end = findIndex(to);

    if (start == -1 || end == -1) {
        return result;
    }

    int n = vertices.size();

    std::vector<int> dist(n, INT_MAX);
    std::vector<int> parent(n, -1);
    std::vector<bool> visited(n, false);

    dist[start] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;

        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] != INT_MAX) {
                if (u == -1 || dist[i] < dist[u] ||
                    (dist[i] == dist[u] && vertices[i] < vertices[u])) {
                    u = i;
                }
            }
        }

        if (u == -1) {
            break;
        }

        visited[u] = true;

        for (const RoadEdge& edge : edges[u]) {
            int v = findIndex(edge.to_vertex);

            // Skip closed roads
            if (v == -1 || visited[v] || closedRoads[u][v]) {
                continue;
            }

            if (dist[u] <= INT_MAX - edge.weight) {
                int newDist = dist[u] + edge.weight;

                if (newDist < dist[v] ||
                    (newDist == dist[v] && parent[v] != -1 &&
                     vertices[u] < vertices[parent[v]])) {
                    dist[v] = newDist;
                    parent[v] = u;
                }
            }
        }
    }

    if (dist[end] == INT_MAX) {
        return result;
    }

    result.reachable = true;
    result.total_cost = dist[end];

    std::vector<std::string> reversePath;

    int current = end;

    while (current != -1) {
        reversePath.push_back(vertices[current]);
        current = parent[current];
    }

    for (int i = static_cast<int>(reversePath.size()) - 1; i >= 0; i--) {
        result.path.push_back(reversePath[i]);
    }

    return result;
}

bool CampusGraph::closeEdge(const std::string& from, const std::string& to) {
    int a = findIndex(from);
    int b = findIndex(to);

    if (a == -1 || b == -1 || a == b) {
        return false;
    }

    bool roadExists = false;

    for (const RoadEdge& edge : edges[a]) {
        if (edge.to_vertex == to) {
            roadExists = true;
            break;
        }
    }

    if (!roadExists || closedRoads[a][b]) {
        return false;
    }

    closedRoads[a][b] = true;
    closedRoads[b][a] = true;

    return true;
}

bool CampusGraph::openEdge(const std::string& from, const std::string& to) {
    int a = findIndex(from);
    int b = findIndex(to);

    if (a == -1 || b == -1 || !closedRoads[a][b]) {
        return false;
    }

    closedRoads[a][b] = false;
    closedRoads[b][a] = false;

    return true;
}
