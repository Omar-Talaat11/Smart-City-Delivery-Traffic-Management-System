# Smart City Delivery & Traffic Management System

## Overview

This project implements a **delivery optimization system** for a smart city environment. The system models a road network, customers, vehicles, and delivery orders, then assigns and routes deliveries efficiently using a combination of **graph algorithms, spatial data structures, priority scheduling, and greedy heuristics**.

The emphasis of the design is on algorithmic correctness, performance, and clean separation of concerns rather than UI or persistence.

---

## Project Structure

```text

├── src/
│   ├── components.cpp        # Core domain entities (Order, Vehicle, Location, Customer)
│   ├── network.cpp           # Road network graph and shortest-path algorithms
│   ├── quad_tree.cpp         # Spatial indexing for fast vehicle lookup
│   ├── route_optimizer.cpp   # Order-to-vehicle assignment and routing logic
│   ├── delivery_system.cpp   # System orchestration and workflow control
│   └── main.cpp              # Program entry point
│
├── include/
│   ├── components.hpp
│   ├── network.hpp
│   ├── quad_tree.hpp
│   ├── route_optimizer.hpp
│   ├── delivery_system.hpp
│   ├── hashing.hpp           # Custom hash table implementation
│   └── delivery_scheduler.hpp# Priority queue (order scheduling)
│
├── data_base/
│   ├── locations.csv         # Map nodes
│   ├── roads.csv             # Road edges with weights
│   ├── roads_updates.csv     # Dynamic road weight updates
│   ├── vehicles.csv          # Initial vehicle data
│   ├── customers.csv         # Customer data
│   └── orders.csv            # Delivery orders
│
├── CMakeLists.txt            # Build configuration
└── build/                    # Generated build files
```
---

## Core Data Structures

### 1. Custom Hash Table

**File:** `hashing.hpp`

* Generic template-based hash table: `HashTable<K, V>`
* Collision handling via **separate chaining** (`std::list` per bucket)
* User-supplied hash function (function pointer)

**Used for:**

* Orders (`orderID → Order`)
* Vehicles (`plate → Vehicle`)
* Customers (`info → Customer`)
* Locations (`name → Location`)

**Why:**

* O(1) average-case lookup
* Explicit control over hashing logic
* Avoids dependency on `std::unordered_map` for educational clarity

---

### 2. Priority Queue (Binary Heap)

**File:** `delivery_scheduler.hpp`

* Custom **min-heap** implemented using `std::vector`
* Stores `std::shared_ptr<T>`
* Ordering defined by `operator<` of the stored type

**Key Operations:**

* Insert: O(log n)
* Peek: O(1)
* Pop: O(log n)
* Rebuild heap (`reorder`)

**Used for:**

* Order scheduling (earliest deadline first, priority tie-break)
* Dijkstra’s algorithm (distance-based ordering)

---

### 3. Quad Tree (Spatial Index)

**File:** `quad_tree.hpp / quad_tree.cpp`

* Hierarchical spatial partitioning of 2D space
* Each node represents an axis-aligned rectangle
* Leaf nodes store up to **4 vehicles**
* Automatic **split and merge** operations

**Supported Queries:**

* Insert / Remove vehicle
* Radius search (vehicles within distance `r`)
* Nearest-neighbor search (with capacity constraint)

**Why:**

* Reduces vehicle lookup from O(n) to ~O(log n)
* Enables real-time spatial queries
* Essential for scalable vehicle assignment

---

### 4. Graph Representation (Road Network)

**File:** `network.hpp / network.cpp`

* Directed weighted graph
* Adjacency list representation:

  * `location → [(neighbor, weight)]`
* Nodes identified by coordinate pairs `(x, y)`

**Auxiliary Structures:**

* Distance map for shortest paths
* Parent pointers for path reconstruction
* Memoization cache for repeated queries

---

## Algorithms Implemented

### 1. Breadth-First Search (BFS)

* Traverses reachable locations level-by-level
* Uses `std::queue` and `std::unordered_set`

**Use case:**

* Connectivity analysis
* Graph traversal utilities

---

### 2. Depth-First Search (DFS)

* Stack-based implementation
* Visits nodes deeply before backtracking

**Use case:**

* Graph exploration
* Structural analysis

---

### 3. Dijkstra’s Shortest Path Algorithm

* Implemented with custom priority queue
* Early termination when target is reached
* Path reconstruction via parent tracking
* **Memoized results** to avoid recomputation

**Time Complexity:**

* O((V + E) log V)

**Optimizations:**

* Cached `(source, target)` results
* Cache invalidation when roads are updated

---

### 4. Merge Sort (Orders)

* Stable, comparison-based sorting
* Orders sorted by:

  1. Earliest deadline
  2. Higher priority

**Why Merge Sort:**

* Predictable O(n log n)
* Works efficiently on vectors of pointers

---

### 5. Binary Search (Orders)

* Searches sorted order list
* Uses overloaded `operator==`

**Time Complexity:** O(log n)

---

## Order Scheduling Strategy

Orders are scheduled using a **priority queue** with the following comparison:

1. Earlier deadline first
2. Higher priority as tie-breaker

This ensures:

* Time-critical deliveries are handled first
* Business priorities are respected

---

## Route Optimization Strategy

**File:** `route_optimizer.hpp / route_optimizer.cpp`

### Assignment Algorithm

* Orders processed in priority order
* Each order assigned to the **nearest feasible vehicle** using the Quad Tree
* Vehicle must have sufficient remaining capacity

### Load Balancing

* Orders distributed approximately evenly:

  * `baseOrders = ⌈orders / vehicles⌉`
* Vehicles temporarily removed from Quad Tree once full

### Route Cost Computation

* Route = sequence of pickup & drop-off stops
* Total cost = sum of shortest paths between consecutive stops
* Uses Dijkstra’s algorithm on the road network

---

## System Orchestration

**File:** `delivery_system.hpp / delivery_system.cpp`

The `DeliverySystem` class coordinates all subsystems:

* Reads data from CSV files
* Initializes spatial and graph structures
* Manages lifecycle of orders and vehicles
* Performs scheduling and route optimization

**Key Responsibilities:**

* Data ingestion
* Order creation and sorting
* Vehicle assignment
* Road updates with cache invalidation

---

## Problem-Solving Techniques Used

* **Algorithmic composition**: priority scheduling + spatial search + shortest path
* **Greedy heuristics** for assignment with practical constraints
* **Spatial pruning** using bounding boxes
* **Memoization** to avoid redundant graph computations
* **Separation of concerns** across clearly defined modules
* **Defensive programming** with explicit error handling

---

## Complexity Analysis

### Hash Table Operations

* Insert: **O(1)** average, **O(n)** worst-case (all keys collide)
* Search: **O(1)** average, **O(n)** worst-case
* Erase: **O(1)** average, **O(n)** worst-case

Used extensively for constant-time access to core entities (orders, vehicles, customers, locations).

---

### Priority Queue (Binary Heap)

Let *n* be the number of elements in the heap:

* Insert: **O(log n)**
* Peek (top element): **O(1)**
* Pop: **O(log n)**
* Rebuild heap (`reorder`): **O(n)**

Used for:

* Order scheduling
* Dijkstra’s shortest path algorithm

---

### Quad Tree Operations

Let *n* be the number of vehicles:

* Insert: **O(log n)** average, **O(n)** worst-case (highly skewed distribution)
* Remove: **O(log n)** average
* Radius query: **O(log n + k)**, where *k* is the number of results
* Nearest neighbor search: **O(log n)** average, **O(n)** worst-case

Spatial pruning significantly reduces practical runtime compared to linear scans.

---

### Graph Algorithms (Road Network)

Let *V* be the number of locations and *E* the number of roads:

* BFS: **O(V + E)**
* DFS: **O(V + E)**
* Dijkstra (single run): **O((V + E) log V)**

**With memoization:**

* Repeated shortest-path queries between the same nodes become **O(1)** after the first computation.

---

### Sorting & Searching Orders

Let *n* be the number of orders:

* Merge Sort: **O(n log n)** (stable, deterministic)
* Binary Search: **O(log n)**

Used to maintain and query an ordered view of delivery requests.

---

### Route Optimization

Let *O* be the number of orders and *V* the number of vehicles:

* Order assignment: **O(O log V)** (priority queue + quad tree)
* Route cost computation: **O(R · (V + E) log V)**, where *R* is the number of route segments

Memoized shortest paths greatly reduce total routing cost in practice.

---

### Overall System Complexity

In practical scenarios, the system achieves:

* Near-logarithmic vehicle lookup
* Amortized constant-time entity access
* Efficient reuse of shortest-path computations

This makes the system scalable for moderately large city maps and delivery fleets.

---

## Summary

This project demonstrates how classical algorithms and data structures—when combined thoughtfully—can solve a complex, real-world problem. The system balances **optimality, performance, and maintainability**, making it suitable as both an academic project and a foundation for further ex
