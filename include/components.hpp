#ifndef COMPONENTS_HPP
#define COMPONENTS_HPP

#include <iostream>
#include <chrono>
#include <functional>
#include <memory>
#include <vector>
#include <utility>
#include <string>

using TimePoint = std::chrono::system_clock::time_point;

class Order; // forward declaration

/* ===================== Location ===================== */
class Location {
private:
    std::string name;
    std::pair<double, double> coord;

public:
    Location() = delete;
    Location(const std::string& s, int x, int y);

    const std::string& getName() const;
    const std::pair<double, double>& getCoordinates() const;
    void displayLocation() const;

    static size_t locationHash(const std::string& st);
};

/* ===================== Vehicle ===================== */
class Vehicle {
private:
    std::string plate;
    int fuel;
    int capacity;
    std::vector<std::shared_ptr<Order>> orders;
    std::string location;

public:
    Vehicle(const std::string& p, int c, const std::string& loc);

    const std::string& getPlate() const;
    int getCapacity() const;
    void addFuel(int f);
    int consumeFuel(int f);

    const std::string getCurrentLocation() const;
    void displayVehicle() const;

    void addOrder(std::shared_ptr<Order> order);
    void updateLocation(std::string newLocation);

    static size_t vehicleHash(const std::string& st);
};

/* ===================== Customer ===================== */
class Customer {
private:
    std::string name;
    std::string phoneNumber;
    std::string location;

public:
    Customer(std::string n, std::string p, std::string loc);

    std::string getInfo() const;
    const std::string getAddress() const;

    static size_t customerHash(const std::string& st);
};

/* ===================== Order ===================== */
class Order {
private:
    static int id;
    int orderID;
    int priority;
    int orderSize;
    std::shared_ptr<Customer> seller;
    std::shared_ptr<Customer> buyer;
    TimePoint ddl;

    void displayTime() const;

public:
    Order(int p, int s,
          std::shared_ptr<Customer> sell,
          std::shared_ptr<Customer> buy,
          int hour, int min);

    int getPriority() const;
    int getOrderSize() const;
    const std::string getSource() const;
    const std::string getDestination() const;
    const TimePoint& getDeadLine() const;

    void displayOrder() const;
    int getID() const;

    static size_t orderHash(const int& st);

    bool operator<(const Order& other) const;
    bool operator>(const Order& other) const;
    bool operator==(const Order& other) const;

    enum class Status{
        Scheduled,
        PickedUp,
        Delivered
    };
};

#endif // COMPONENTS_HPP
