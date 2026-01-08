#pragma once

#include <unordered_map>
#include <vector>
#include <memory>
#include <string>

#include "components.hpp"
#include "quad_tree.hpp"
#include "delivery_scheduler.hpp"
#include "network.hpp"

class RouteOptimizer {
private:
    RoadNetwork& network;

public:
    RouteOptimizer();

    std::unordered_map<
        std::string,
        std::pair<std::vector<std::string>, double>
    > route(
        std::shared_ptr<QuadTreeNode>& vehicles,
        PriorityQueue<Order>& OrdersScheduler,
        HashTable<int, std::shared_ptr<Order>>& ordersTable,
        HashTable<std::string, std::shared_ptr<Vehicle>>& vehiclesTable,
        HashTable<std::string, std::shared_ptr<Location>>& locationsTable
    );
};
