#include "network.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <cfloat>

void RoadNetwork::readLocations(){
    std::ifstream file("data_base/locations.csv");

    if(!file.is_open())
        throw std::runtime_error("Incorrect locations file name");
    
    std::string line;
    while(std::getline(file,line)){
        std::istringstream iss(line);
        int x,y;
        iss >> x >> y;
        addLocation({x,y});
        // std::cout<<"added "<<x<<" "<<y<<std::endl;
    }
}

void RoadNetwork::readRoads(){
    std::ifstream file("data_base/roads.csv");

    if(!file.is_open())
        throw std::runtime_error("Incorrect roads file name");
    
    std::string line;
    while(std::getline(file,line)){
        std::istringstream iss(line);
        int x1,y1,x2,y2;
        double w;
        iss >> x1 >> y1 >> x2 >> y2 >> w;
        addRoad({x1,y1},{x2,y2},w);
    }
}

void RoadNetwork::readMap(){
    readLocations();
    readRoads();
}

/* ===================== BFS ===================== */
std::vector<std::pair<int, int>> RoadNetwork::bfs(const std::pair<int, int>& start) {
    std::unordered_set<std::pair<int, int>,pair_hash> visited;
    std::queue<std::pair<int, int>> q;
    std::vector<std::pair<int, int>> r;

    q.push(start);
    visited.insert(start);

    while (!q.empty()) {
        auto curr = q.front(); q.pop();
        r.push_back(curr);

        for (const auto& [n, _] : getNeighbors(curr)) {
            if (!visited.count(n)) {
                visited.insert(n);
                q.push(n);
            }
        }
    }
    return r;
}

/* ===================== DFS ===================== */
std::vector<std::pair<int, int>> RoadNetwork::dfs(const std::pair<int, int>& start) {
    std::unordered_set<std::pair<int, int>,pair_hash> visited;
    std::stack<std::pair<int, int>> st;
    std::vector<std::pair<int, int>> r;

    st.push(start);

    while (!st.empty()) {
        std::pair<int, int> curr = st.top(); st.pop();
        if (visited.count(curr)) continue;

        visited.insert(curr);
        r.push_back(curr);

        for (const auto& [n, _] : getNeighbors(curr))
            if (!visited.count(curr))
                st.push(n);
    }
    return r;
}

/* ===================== In-Degree ===================== */
int RoadNetwork::inDegree(const std::pair<int, int>& location) const {
    if (!adjList.count(location))
        throw std::runtime_error("Location doesn't exist");

    int c = 0;
    for (const auto& [_, roads] : adjList)
        for (const auto& [v, __] : roads)
            if (v == location) c++;

    return c;
}

/* ===================== Constructor ===================== */
RoadNetwork::RoadNetwork(){
    readMap();
}
/* ===================== Modifiers ===================== */
void RoadNetwork::addRoad(const std::pair<int, int>& location, const std::pair<int, int>& neighbor, double weight) {
    if(!searchLocation(location)) {
        std::cout<<location.first<<" "<<location.second<<" was not inserted\n";
        addLocation(location);
    }
    if(!searchLocation(neighbor)) {
        std::cout<<neighbor.first<<" "<<neighbor.second<<" was not inserted\n";
        addLocation(neighbor);
    }
    adjList[location].push_back({neighbor, weight});
    // adjList[neighbor].push_back({location, weight});
}

void RoadNetwork::removeRoad(const std::pair<int, int>& location, const std::pair<int, int>& neighbor) {
    auto it = adjList.find(location);
    if (it == adjList.end())
        throw std::runtime_error("Road doesn't exist");

    auto& roads = it->second;
    roads.erase(
        std::remove_if(roads.begin(), roads.end(),
                       [&](auto& r){ return r.first == neighbor; }),
        roads.end()
    );
}

bool RoadNetwork::searchRoad(const std::pair<int, int>& location, const std::pair<int, int>& neighbor) {
    auto it = adjList.find(location);
    if (it == adjList.end())
        throw std::runtime_error("Location doesn't exist");

    for (const auto& r : it->second)
        if (r.first == neighbor)
            return true;

    return false;
}

void RoadNetwork::updateRoad(const std::pair<int, int>& location, const std::pair<int, int>& neighbor, double weight) {
    auto it = adjList.find(location);
    if (it == adjList.end())
        throw std::runtime_error("Location doesn't exist");

    for (auto& r : it->second) {
        if (r.first == neighbor) {
        //     std::cout << "Updating road from " << location.first << "," << location.second 
        //   << " to " << neighbor.first << "," << neighbor.second << std::endl;

            r.second = weight;
            computed_costs.clear();
            return;
        }
    }
    std::cout<<location.first<<" "<<location.second<<" to "<<neighbor.first<<" "<<neighbor.second<<std::endl;
    throw std::runtime_error("Road doesn't exist");
}

double RoadNetwork::getRoadWeight(const std::pair<int, int>& location, const std::pair<int, int>& neighbor) {
    auto it = adjList.find(location);
    if (it == adjList.end())
        throw std::runtime_error("Location doesn't exist");

    for (const auto& r : it->second)
        if (r.first == neighbor)
            return r.second;

    throw std::runtime_error("No edge found");
}



/* ===================== Locations ===================== */
void RoadNetwork::addLocation(const std::pair<int, int>& location) {
    adjList.emplace(location, std::vector<std::pair<std::pair<int,int>, double>>{});
}

void RoadNetwork::removeLocation(const std::pair<int, int>& location) {
    adjList.erase(location);
    for (auto& [_, roads] : adjList)
        removeRoad(_, location);
}

bool RoadNetwork::searchLocation(const std::pair<int, int>& location) {
    return adjList.count(location);
}

int RoadNetwork::getLocationsCount() {
    return adjList.size();
}

const std::vector<std::pair<std::pair<int, int>, double>>&
RoadNetwork::getNeighbors(const std::pair<int, int>& location) {
    auto it = adjList.find(location);
    if (it == adjList.end())
    {
        std::cout<<location.first<<" "<<location.second;
        throw std::runtime_error("Location doesn't exist");

    }
    return it->second;
}

/* ===================== Dijkstra ===================== */
std::pair<std::vector<std::pair<int, int>>,double> RoadNetwork::shortest_path(const std::pair<int, int>& init, const std::pair<int, int>& target) const {
    // std::cout<<"entered"<<std::endl;
    auto key = std::make_pair(init, target);

    if(computed_costs.count(key)) 
        return computed_costs.at(key);

    PriorityQueue<std::pair<double,std::pair<int, int>>> pq;
    std::unordered_map<std::pair<int,int>, std::pair<double,std::pair<int, int>>,pair_hash> dist;

    for (const auto& [n,_] : adjList)
        dist[n] = {DBL_MAX, {-1,-1}};

    pq.insert(std::make_shared<std::pair<double,std::pair<int, int>>>(0.0, init));
    dist[init] = {0.0, {-1,-1}};
    // std::cout<<"New node"
    while (!pq.empty()) {
        auto top = pq.peek(); pq.pop();
        // std::cout << "Top: " << top->first << " (" << top->second.first << "," << top->second.second << ")\n";
        double d = top->first;
        std::pair<int, int> u = top->second;


        if (d > dist[u].first) continue;
        if (u == target) {
            break;
        }

        if (adjList.find(u) == adjList.end()) {
            continue;
        }

        for (const auto& [v, w] : adjList.at(u)) {
            if (dist[v].first > d + w) {
                dist[v] = {d + w, u};
                pq.insert(std::make_shared<std::pair<double,std::pair<int, int>>>(d + w, v));
            }
        }
    }


    if (dist[target].first == DBL_MAX) {
        // std::cout<<"exited"<<std::endl;
        // unreachable
        std::cout<< init.first<<" "<<init.second<<" to "<<target.first<<" "<<target.second;
        std::cout << " is Unreachable"<<std::endl;
        return {{}, DBL_MAX};
    }
    std::vector<std::pair<int, int>> path;
    auto v = target;
    while (v != std::pair<int,int>(-1,-1))
    {
        path.push_back(v);

        auto it = dist.find(v);
        if (it == dist.end()) {
            break; // safety net
        }

        v = it->second.second;
    }

    std::reverse(path.begin(), path.end());
    computed_costs.emplace(
    std::make_pair(init, target),
    std::make_pair(path, dist[target].first)
    );
    // std::cout<<"exited"<<std::endl;
    // std::cout << "Cost = "<<dist[target].first<<std::endl;
    return {path,dist[target].first};
}

RoadNetwork& RoadNetwork::instance() {
    static RoadNetwork instance;
    return instance;
}