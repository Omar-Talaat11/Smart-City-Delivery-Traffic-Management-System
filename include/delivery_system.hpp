#pragma once

#include <memory>
#include <vector>
#include <string>
#include <unordered_map>

#include "delivery_scheduler.hpp"
#include "quad_tree.hpp"
#include "route_optimizer.hpp"
#include "hashing.hpp"
#include "network.hpp"

class DeliverySystem {
private:
    RoadNetwork& network;

    std::shared_ptr<QuadTreeNode> vehicles;
    std::vector<std::string> vehiclesVec;

    PriorityQueue<Order> OrdersScheduler;

    std::vector<std::shared_ptr<Order>> orders;
    std::vector<std::shared_ptr<Customer>> Customers;

    HashTable<int, std::shared_ptr<Order>>       ordersTable;
    HashTable<int, Order::Status>                ordersStatus;
    HashTable<std::string, std::shared_ptr<Customer>> customersTable;
    HashTable<std::string, std::shared_ptr<Vehicle>>  vehiclesTable;
    HashTable<std::string, std::shared_ptr<Location>> locationsTable;

    /* internal helpers */
    void merge(std::vector<std::shared_ptr<Order>>& vec, int left, int mid, int right);
    void mergeSort(std::vector<std::shared_ptr<Order>>& vec, int left, int right);
    void sortOrders();
    int binarySearch(const std::shared_ptr<Order>& order) const;

    void readVehicles();
    void readCustomers();
    void readOrders();

public:
    DeliverySystem();

    void assignTopOrder();

    void addVehicle(const std::string& plate, int capacity,
                    const std::string& location, int x, int y);

    std::shared_ptr<Customer> addCustomer(std::string name, std::string phone,
                                          std::string location, int x, int y);

    void addNewOrder(int price, int size, std::string seller,
                     std::string buyer, int hour, int min);

    std::unordered_map<
        std::shared_ptr<Vehicle>,
        std::pair<std::vector<std::string>, double>
    > optimizeRoutes();

    void initSystem();

    void viewTopOrder() const;

    std::pair<
        std::pair<int,int>,
        std::pair<int,int>
    > getTopOrderStops() const;

    void updateRoads();
};
