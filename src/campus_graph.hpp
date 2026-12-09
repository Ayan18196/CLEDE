#pragma once
#include "models.hpp"
#include <vector>
#include <string>

class CampusGraph {
private:
    std::vector<std::string> vertices;
    std::vector<std::vector<RoadEdge>> edges;
    std::vector<std::vector<bool>> closedRoads;

    int findIndex(const std::string& id) const;

public:
    bool addVertex(const std::string& id);
    bool addEdge(const std::string& from, const std::string& to, int weight);
    bool hasVertex(const std::string& id) const;

    bool closeEdge(const std::string& from, const std::string& to);
    bool openEdge(const std::string& from, const std::string& to);

    RouteResult shortestPath(const std::string& from, const std::string& to) const;
};
