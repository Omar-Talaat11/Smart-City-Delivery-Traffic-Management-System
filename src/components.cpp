#include "components.hpp"
#include <ctime>
#include <iomanip>
/* ===================== Location ===================== */
Location::Location(const std::string& s, int x, int y)
    : name(s), coord(x, y) {}

const std::string& Location::getName() const {
    return name;
}

const std::pair<double, double>& Location::getCoordinates() const {
    return coord;
}

void Location::displayLocation() const {
    std::cout << coord.first<<","<<coord.second;
}

size_t Location::locationHash(const std::string& st) {
    return std::hash<std::string>{}(st);
}

/* ===================== Vehicle ===================== */
Vehicle::Vehicle(const std::string& p, int c, const std::string& loc)
    : plate(p), fuel(100), capacity(c), location(loc) {}

const std::string& Vehicle::getPlate() const {
    return plate;
}

int Vehicle::getCapacity() const {
    return capacity;
}

void Vehicle::addFuel(int f) {
    fuel += f;
    fuel = std::min(100,fuel);
}

int Vehicle::consumeFuel(int f) {
    fuel -= f;
    return fuel;
}

const std::string Vehicle::getCurrentLocation() const {
    return location;
}

void Vehicle::displayVehicle() const {
    std::cout << "Vehicle : " << plate
              << " with remaining fuel = " << fuel
              << "% and remaining capacity = " << capacity << std::endl;
}

void Vehicle::addOrder(std::shared_ptr<Order> order){
    orders.push_back(order);
    capacity -= order->getOrderSize();
}

void Vehicle::updateLocation(std::string newLocation){
    location = newLocation;
}

size_t Vehicle::vehicleHash(const std::string& st) {
    return std::hash<std::string>{}(st);
}

/* ===================== Customer ===================== */
Customer::Customer(std::string n, std::string p, std::string loc)
    : name(n), phoneNumber(p), location(loc) {}

std::string Customer::getInfo() const {
    return name + phoneNumber;
}

const std::string Customer::getAddress() const {
    return location;
}

size_t Customer::customerHash(const std::string& st) {
    return std::hash<std::string>{}(st);
}

/* ===================== Order ===================== */
int Order::id = 1;

Order::Order(int p, int s,
             std::shared_ptr<Customer> sell,
             std::shared_ptr<Customer> buy,
             int hour, int min)
    : orderID(id++),
      priority(p),
      orderSize(s),
      seller(sell),
      buyer(buy) 
{
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm = *std::localtime(&t);

    tm.tm_hour = hour;
    tm.tm_min = min;
    tm.tm_sec = 0;

    ddl = std::chrono::system_clock::from_time_t(std::mktime(&tm));
}

int Order::getPriority() const {
    return priority;
}

int Order::getOrderSize() const {
    return orderSize;
}

const std::string Order::getSource() const {
    return seller->getAddress();
}

const std::string Order::getDestination() const {
    return buyer->getAddress();
}

const TimePoint& Order::getDeadLine() const {
    return ddl;
}

void Order::displayTime() const {
    std::time_t t = std::chrono::system_clock::to_time_t(ddl);
    std::tm tm = *std::localtime(&t);
    std::cout << tm.tm_hour << " : "
              << tm.tm_min;
}


void Order::displayOrder() const {
    std::cout << "Order " << orderID
              << " has priority = " << priority
              << " , is from : "<<seller->getAddress();
    std::cout << " to : "<<buyer->getAddress();
    std::cout << " at : ";
    displayTime();
    std::cout << std::endl;
}

int Order::getID() const{
    return orderID;
}

size_t Order::orderHash(const int& st) {
    return std::hash<int>{}(st);
}

bool Order::operator<(const Order& other) const {
    if (ddl != other.ddl)
        return ddl < other.ddl;      // earlier deadline first
    return priority > other.priority;
}

bool Order::operator>(const Order& other) const {
    if (ddl != other.ddl)
        return ddl > other.ddl;
    return priority < other.priority;
}

bool Order::operator==(const Order& other) const {
    return orderID == other.orderID;
}
