#include "quad_tree.hpp"

/* ===================== Constructor ===================== */
QuadTreeNode::QuadTreeNode(double x1, double x2, double y1, double y2,
        HashTable<std::string,std::shared_ptr<Location>> & locTable,
        HashTable<std::string,std::shared_ptr<Vehicle>> & vecTable)
    : x_min(x1), x_max(x2), y_min(y1), y_max(y2),locationsTable(locTable),vehiclesTable(vecTable){}

/* ===================== Helpers ===================== */
bool QuadTreeNode::isInside(const std::string& newlocation) const {
    auto [x, y] = locationsTable.search(newlocation)->getCoordinates();
    return x >= x_min && x < x_max && y >= y_min && y < y_max;
}

/* ===================== Split ===================== */
void QuadTreeNode::split() {
    double x_mid = (x_max + x_min) / 2;
    double y_mid = (y_max + y_min) / 2;

    children.resize(4);
    children[0] = std::make_shared<QuadTreeNode>(x_min, x_mid, y_min, y_mid,locationsTable,vehiclesTable); // NW
    children[1] = std::make_shared<QuadTreeNode>(x_mid, x_max, y_min, y_mid,locationsTable,vehiclesTable); // NE
    children[2] = std::make_shared<QuadTreeNode>(x_min, x_mid, y_mid, y_max,locationsTable,vehiclesTable); // SW
    children[3] = std::make_shared<QuadTreeNode>(x_mid, x_max, y_mid, y_max,locationsTable,vehiclesTable); // SE

    for (auto& vehicle : vehicles) {
        auto location = vehiclesTable.search(vehicle)->getCurrentLocation();
        for (auto& child : children) {
            if (child->isInside(location)) {
                child->insert(vehicle);
                break;
            }
        }
    }
    vehicles.clear();
}

/* ===================== Insert ===================== */
void QuadTreeNode::insert(const std::string& newVehicle) {
    auto vehiclePtr = vehiclesTable.search(newVehicle);
    if (!vehiclePtr) {
        std::cerr << "Error: Vehicle " << newVehicle << " not found!" << std::endl;
        return;
    }
    auto loc = vehiclePtr->getCurrentLocation();
    // auto loc = vehiclesTable.search(newVehicle)->getCurrentLocation();
    if (!isInside(loc))
        return;

    if (!children.empty()) {
        for (auto& child : children) {
            if (child->isInside(loc)) {
                child->insert(newVehicle);
                return;
            }
        }
    } else {
        if (vehicles.size() == 4) {
            split();
            insert(newVehicle);
        } else {
            using namespace std;
            count++;
            vehicles.push_back(newVehicle);
        }
    }
}

/* ===================== Radius Query ===================== */
void QuadTreeNode::radiusQuery(const std::pair<double,double>& center,
                               double r,
                               std::vector<std::string>& nodes) const {

    auto [cx, cy] = center;

    double x = std::max(x_min, std::min(cx, x_max));
    double y = std::max(y_min, std::min(cy, y_max));

    double dx = cx - x;
    double dy = cy - y;

    if (dx*dx + dy*dy > r*r)
        return;

    if (children.empty()) {
        for (auto& vehicle : vehicles) {
            auto loc = vehiclesTable.search(vehicle)->getCurrentLocation();
            auto [vx, vy] = locationsTable.search(loc)->getCoordinates();
            double px = vx - cx;
            double py = vy - cy;
            if (px*px + py*py <= r*r)
                nodes.push_back(loc);
        }
        return;
    }

    for (auto& child : children)
        child->radiusQuery(center, r, nodes);
}

/* ===================== Public Radius ===================== */
std::vector<std::string>
QuadTreeNode::nodesInRadius(const std::pair<double,double>& center, double r) const {
    std::vector<std::string> nodes;
    radiusQuery(center, r, nodes);
    return nodes;
}

/* ===================== Nearest Neighbor ===================== */
std::string
QuadTreeNode::nearest(const std::shared_ptr<Location>& center,
                      double & bestDistSq,int cap) const {

    std::string best = "";
    auto [cx, cy] = center->getCoordinates();

    double closestX = std::max(x_min, std::min(cx, x_max));
    double closestY = std::max(y_min, std::min(cy, y_max));

    double dx = cx - closestX;
    double dy = cy - closestY;
    double distNodeSq = dx*dx + dy*dy;

    if (distNodeSq > bestDistSq)
        return "";

    if (children.empty()) {
        for (auto& vehicle : vehicles) {
            auto v = vehiclesTable.search(vehicle);
            auto loc = v->getCurrentLocation();
            auto [x, y] = locationsTable.search(loc)->getCoordinates();
            double dxx = x - cx;
            double dyy = y - cy;
            double dist = dxx*dxx + dyy*dyy;

            if (dist < bestDistSq && cap <= v->getCapacity()) {
                bestDistSq = dist;
                best = vehicle;
            }
        }
        return best;
    }

    for (auto& child : children) {
        auto candidate = child->nearest(center, bestDistSq,cap);
        if (candidate!="")
            best = candidate;
    }

    return best;
}

std::string
QuadTreeNode::nearest(const std::string& c, int cap) const {
    double bestDist = std::numeric_limits<double>::max();
    // std::cout<<"entered here 1\n";
    const std::shared_ptr<Location> center = locationsTable.search(c);
    // center->displayLocation();
    return nearest(center, bestDist,cap);

}

bool QuadTreeNode::remove(const std::string& vehicle) {
    // Leaf node
    if (children.empty()) {
        auto it = std::find(vehicles.begin(), vehicles.end(), vehicle);
        if (it != vehicles.end()) {
            vehicles.erase(it); // remove only this vehicle
            return true;        // stop immediately
        }
        return false;           // vehicle not found
    }

    // Non-leaf: check children one by one
    for (auto &child : children) {
        if (child->remove(vehicle)) {
            tryMerge();
            return true;        // stop as soon as removed
        }
    }

    return false;               // vehicle not found in any child
}

void QuadTreeNode::tryMerge() {
    if (children.empty()) return; // nothing to merge

    // Only merge if all children are leaf nodes
    for (auto &child : children) {
        if (!child->children.empty()) return;
    }

    // Count total vehicles
    int totalVehicles = 0;
    for (auto &child : children)
        totalVehicles += child->vehicles.size();

    if (totalVehicles > 4) return; // cannot merge, too many vehicles

    // Move vehicles from children to parent
    vehicles.clear();
    for (auto &child : children) {
        vehicles.insert(vehicles.end(), child->vehicles.begin(), child->vehicles.end());
        child->vehicles.clear(); // clear child vehicles
    }

    // Remove children
    children.clear();
}


int QuadTreeNode::size() const {
    if(children.empty()) return vehicles.size();
    int c = 0;
    for(auto& child : children) c += child->size();
    return c;
}
