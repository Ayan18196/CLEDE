#pragma once
#include "models.hpp"
#include <vector>
#include <string>

class CampusGraph {
private:
    std::vector<std::string> vertices;
    std::vector<std::vector<RoadEdge>> edges;

    int findIndex(const std::string& id) const;

public:
    bool addVertex(const std::string& id);
    bool addEdge(const std::string& from, const std::string& to, int weight);
    bool hasVertex(const std::string& id) const;

    RouteResult shortestPath(const std::string& from, const std::string& to) const;
};
