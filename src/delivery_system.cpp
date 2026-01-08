#include "delivery_system.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

DeliverySystem::DeliverySystem()
    : network(RoadNetwork::instance()),
      ordersTable(200, Order::orderHash),
      ordersStatus(200, Order::orderHash),
      customersTable(200, Customer::customerHash),
      vehiclesTable(200, Vehicle::vehicleHash),
      locationsTable(200, Location::locationHash)
{}

/* ================= SORTING ================= */

void DeliverySystem::merge(vector<shared_ptr<Order>>& vec, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<shared_ptr<Order>> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = vec[left + i];
    for (int i = 0; i < n2; i++) R[i] = vec[mid + 1 + i];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        vec[k++] = (*L[i] < *R[j]) ? L[i++] : R[j++];
    }

    while (i < n1) vec[k++] = L[i++];
    while (j < n2) vec[k++] = R[j++];
}

void DeliverySystem::mergeSort(vector<shared_ptr<Order>>& vec, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(vec, left, mid);
    mergeSort(vec, mid + 1, right);
    merge(vec, left, mid, right);
}

void DeliverySystem::sortOrders() {
    if (!orders.empty())
        mergeSort(orders, 0, orders.size() - 1);
}

int DeliverySystem::binarySearch(const shared_ptr<Order>& order) const {
    int l = 0, r = orders.size() - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (*orders[m] == *order) return m;
        (*order < *orders[m]) ? r = m - 1 : l = m + 1;
    }
    return -1;
}

/* ================= FILE READERS ================= */

void DeliverySystem::readVehicles() {
    ifstream file("data_base/vehicles.csv");
    if (!file) throw runtime_error("Incorrect vehicles file name");

    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        string plate, loc;
        int cap, x, y;
        iss >> plate >> cap >> loc >> x >> y;
        addVehicle(plate, cap, loc, x, y);
    }
}

void DeliverySystem::readCustomers() {
    ifstream file("data_base/customers.csv");
    if (!file) throw runtime_error("Incorrect customers file name");

    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        string name, phone, loc;
        int x, y;
        iss >> name >> phone >> loc >> x >> y;
        addCustomer(name, phone, loc, x, y);
    }
}

void DeliverySystem::readOrders() {
    ifstream file("data_base/orders.csv");
    if (!file) throw runtime_error("Incorrect orders file name");

    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        string sell, buy;
        int p, s, h, m;
        iss >> p >> s >> sell >> buy >> h >> m;
        addNewOrder(p, s, sell, buy, h, m);
    }
}

/* ================= CORE LOGIC ================= */

void DeliverySystem::assignTopOrder() {
    vector<shared_ptr<Order>> delayed;

    while (true) {
        int orderID = OrdersScheduler.peekOrder();
        auto order = ordersTable.search(orderID);
        OrdersScheduler.pop();

        string vehicleID = vehicles->nearest(order->getSource(), order->getOrderSize());
        auto vehicle = vehiclesTable.search(vehicleID);

        order->displayOrder();

        if (vehicle) {
            vehicle->addOrder(order);
            cout << "is assigned to: ";
            vehicle->displayVehicle();
            cout << endl;

            ordersStatus.search(orderID) = Order::Status::PickedUp;
            vehicle->updateLocation(order->getDestination());
            ordersStatus.search(orderID) = Order::Status::Delivered;
            break;
        }

        delayed.push_back(order);
    }

    for (auto& o : delayed)
        OrdersScheduler.insert(o);
}

void DeliverySystem::addVehicle(const string& p, int c,
                                const string& loc, int x, int y) {
    auto l = make_shared<Location>(loc, x, y);
    auto v = make_shared<Vehicle>(p, c, loc);

    vehiclesTable.insert(v->getPlate(), v);
    vehiclesVec.push_back(v->getPlate());
    locationsTable.insert(loc, l);
}

shared_ptr<Customer>
DeliverySystem::addCustomer(string n, string p, string loc, int x, int y) {
    auto l = make_shared<Location>(loc, x, y);
    auto c = make_shared<Customer>(n, p, loc);

    Customers.push_back(c);
    customersTable.insert(c->getInfo(), c);
    locationsTable.insert(loc, l);

    return c;
}

void DeliverySystem::addNewOrder(int p, int s, string sell,
                                 string buy, int hour, int min) {
    auto order = make_shared<Order>(
        p, s,
        customersTable.search(sell),
        customersTable.search(buy),
        hour, min
    );

    orders.push_back(order);
    ordersTable.insert(order->getID(), order);
    OrdersScheduler.insert(order);
    ordersStatus.insert(order->getID(), Order::Status::Scheduled);

    sortOrders();
}

unordered_map<shared_ptr<Vehicle>, pair<vector<string>, double>>
DeliverySystem::optimizeRoutes() {
    RouteOptimizer router;

    auto raw = router.route(
        vehicles, OrdersScheduler,
        ordersTable, vehiclesTable, locationsTable
    );

    unordered_map<shared_ptr<Vehicle>, pair<vector<string>, double>> result;
    for (auto& [plate, route] : raw) {
        result.insert({ vehiclesTable.search(plate), route });
    }
    return result;
}

void DeliverySystem::initSystem() {
    readVehicles();
    readCustomers();
    readOrders();

    vehicles = make_shared<QuadTreeNode>(0, 100, 0, 100, locationsTable, vehiclesTable);
    for (auto& v : vehiclesVec)
        vehicles->insert(v);
}

void DeliverySystem::viewTopOrder() const {
    int orderID = OrdersScheduler.peekOrder();
    auto order = ordersTable.search(orderID);

    cout << "Next order ID : " << orderID << endl;
    cout << "Order is from Customer at address: "
         << order->getSource() << " to "
         << order->getDestination() << endl;
}

pair<pair<int,int>, pair<int,int>>
DeliverySystem::getTopOrderStops() const {
    int id = OrdersScheduler.peekOrder();
    auto o = ordersTable.search(id);

    return {
        locationsTable.search(o->getSource())->getCoordinates(),
        locationsTable.search(o->getDestination())->getCoordinates()
    };
}

void DeliverySystem::updateRoads() {
    ifstream file("data_base/roads_updates.csv");
    if (!file) throw runtime_error("Incorrect roads_updates file name");

    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        int x1, y1, x2, y2, w;
        iss >> x1 >> y1 >> x2 >> y2 >> w;
        network.updateRoad({x1, y1}, {x2, y2}, w);
    }
}
