#ifndef QUAD_TREE_HPP
#define QUAD_TREE_HPP

#include <vector>
#include <memory>
#include <string>
#include <limits>
#include <algorithm>
#include "hashing.hpp"
#include "components.hpp"

class QuadTreeNode {
private:
    int count = 0;
    double x_min, x_max, y_min, y_max;
    std::vector<std::string> vehicles;
    std::vector<std::shared_ptr<QuadTreeNode>> children; // NW, NE, SW, SE
    HashTable<std::string,std::shared_ptr<Location>>& locationsTable;
    HashTable<std::string,std::shared_ptr<Vehicle>>& vehiclesTable;

    void split();
    void radiusQuery(const std::pair<double,double>& center,
                     double r,
                     std::vector<std::string>& nodes) const;

    std::string nearest(const std::shared_ptr<Location>& center,
                        double &bestDistSq,int cap) const;

public:
    QuadTreeNode(double x1, double x2, double y1, double y2,
                 HashTable<std::string,std::shared_ptr<Location>>& locationsTable,
                 HashTable<std::string,std::shared_ptr<Vehicle>>& vehiclesTable);

    bool isInside(const std::string& newlocation) const;
    void insert(const std::string& newVehicle);

    std::vector<std::string> nodesInRadius(const std::pair<double,double>& center, double r) const;

    std::string nearest(const std::string& center, int cap) const;

    bool remove(const std::string& vehicle);

    void tryMerge();

    int size() const;
};

#endif // QUAD_TREE_HPP
