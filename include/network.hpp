#ifndef ROAD_NETWORK_HPP
#define ROAD_NETWORK_HPP

#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <memory>
#include <stdexcept>

#include "hashing.hpp"
#include "delivery_scheduler.hpp"

struct pair_pair_hash {
    size_t operator()(
        const std::pair<std::pair<int,int>, std::pair<int,int>>& p
    ) const noexcept {
        size_t h1 = std::hash<int>()(p.first.first);
        size_t h2 = std::hash<int>()(p.first.second);
        size_t h3 = std::hash<int>()(p.second.first);
        size_t h4 = std::hash<int>()(p.second.second);

        return ((h1 ^ (h2 << 1)) >> 1) ^ (h3 << 1) ^ (h4 << 2);
    }
};


struct pair_hash {
    std::size_t operator()(const std::pair<int,int>& p) const {
        return std::hash<int>()(p.first) ^ (std::hash<int>()(p.second) << 1);
    }
};

class RoadNetwork {
private:
    // static RoadNetwork instance;
    RoadNetwork();
    RoadNetwork(const RoadNetwork&) = delete;
    RoadNetwork& operator=(const RoadNetwork&) = delete;
    RoadNetwork(RoadNetwork&&) = delete;
    RoadNetwork& operator=(RoadNetwork&&) = delete;

    std::unordered_map<std::pair<int, int>, std::vector<std::pair<std::pair<int, int>, double>>,pair_hash> adjList;

    int inDegree(const std::pair<int, int>& location) const;

    void readLocations();
    void readRoads();
    void readMap();

    mutable std::unordered_map<
        std::pair<std::pair<int, int>,std::pair<int, int>>,
        std::pair<std::vector<std::pair<int, int>>,double>,
        pair_pair_hash
        > computed_costs;

public:
    static RoadNetwork& instance(); 
    std::vector<std::pair<int, int>> bfs(const std::pair<int, int>& start);
    std::vector<std::pair<int, int>> dfs(const std::pair<int, int>& start);
    void addRoad(const std::pair<int, int>& location, const std::pair<int, int>& neighbor, double weight);
    void removeRoad(const std::pair<int, int>& location, const std::pair<int, int>& neighbor);
    bool searchRoad(const std::pair<int, int>& location, const std::pair<int, int>& neighbor);
    void updateRoad(const std::pair<int, int>& location, const std::pair<int, int>& neighbor, double weight);
    double getRoadWeight(const std::pair<int, int>& location, const std::pair<int, int>& neighbor);

    int getRoadsCount();
    void addLocation(const std::pair<int, int>& location);
    void removeLocation(const std::pair<int, int>& location);
    bool searchLocation(const std::pair<int, int>& location);
    int getLocationsCount();

    const std::vector<std::pair<std::pair<int, int>, double>>& getNeighbors(const std::pair<int, int>& location);

    std::pair<std::vector<std::pair<int, int>>,double> shortest_path(const std::pair<int, int>& init, const std::pair<int, int>& target) const;
};

#endif // ROAD_NETWORK_HPP
