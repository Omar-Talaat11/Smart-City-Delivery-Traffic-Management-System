#include "route_optimizer.hpp"

#include <stdexcept>

using namespace std;

RouteOptimizer::RouteOptimizer()
    : network(RoadNetwork::instance())
{}

unordered_map<string, pair<vector<string>, double>>
RouteOptimizer::route(
    shared_ptr<QuadTreeNode>& vehicles,
    PriorityQueue<Order>& OrdersScheduler,
    HashTable<int, shared_ptr<Order>>& ordersTable,
    HashTable<string, shared_ptr<Vehicle>>& vehiclesTable,
    HashTable<string, shared_ptr<Location>>& locationsTable
) {
    int nV = vehicles->size();
    int nO = OrdersScheduler.size();

    if (nV == 0) return {};

    int baseOrders = nO / nV + 1;
    int extra = nO % nV;

    unordered_map<string, int> countOrders;
    unordered_map<string, pair<vector<string>, double>> stops;
    vector<string> used_vehicles;

    while (!OrdersScheduler.empty()) {
        auto orderID = OrdersScheduler.peekOrder();
        auto order = ordersTable.search(orderID);

        string vehicleID = vehicles->nearest(
            order->getSource(),
            order->getOrderSize()
        );

        shared_ptr<Vehicle> v = vehiclesTable.search(vehicleID);
        if (!v) {
            throw runtime_error("No vehicle available for order");
        }

        string plate = v->getPlate();

        if (countOrders[plate] >= baseOrders) {
            vehicles->remove(vehicleID);
            continue;
        }

        if (!stops.count(plate)) {
            stops[plate].first.push_back(v->getCurrentLocation());
        }

        v->addOrder(order);
        v->updateLocation(order->getDestination());

        stops[plate].first.push_back(order->getSource());
        stops[plate].first.push_back(order->getDestination());

        countOrders[plate]++;

        if (countOrders[plate] >= baseOrders) {
            vehicles->remove(vehicleID);
            if (--extra == 0) {
                baseOrders--;
            }
            used_vehicles.push_back(plate);
        }

        OrdersScheduler.pop();
    }

    for (auto& v : used_vehicles) {
        vehicles->insert(v);
    }

    for (auto& [plate, stop] : stops) {
        auto& route = stop.first;
        double cost = 0;

        for (int i = 1; i < route.size(); i++) {
            cost += network.shortest_path(
                locationsTable.search(route[i - 1])->getCoordinates(),
                locationsTable.search(route[i])->getCoordinates()
            ).second;
        }

        stop.second = cost;
    }

    return stops;
}
