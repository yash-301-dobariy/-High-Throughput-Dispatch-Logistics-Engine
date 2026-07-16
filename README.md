# 🚚 High-Throughput Dispatch Logistics Engine

This project simulates a modern logistics routing engine capable of parsing real OpenStreetMap data, dynamically updating road conditions, computing shortest paths using A* search, verifying network connectivity with Rollback DSU, and optimizing multi-stop deliveries using Branch & Bound with Dynamic Programming.

A high-performance logistics routing engine built in **C++** that combines graph algorithms, dynamic connectivity, and combinatorial optimization to simulate real-world dispatch and delivery routing.

The system parses **OpenStreetMap (OSM)** data, constructs a dynamic road network, computes shortest paths using **A***, supports live traffic simulation through road closures and congestion updates, performs connectivity verification using **Rollback DSU**, and optimizes multi-stop deliveries using **Branch & Bound + Dynamic Programming**.

---

## 🚀 Features

* 🌍 Parse real OpenStreetMap (.osm) road network data
* 🗺️ Dynamic graph construction using adjacency lists
* 🚗 A* shortest path algorithm with Haversine heuristic
* 🚦 Dynamic traffic simulation

  * Traffic congestion updates
  * Temporary road closures
* 🔗 Dynamic connectivity checking using Rollback DSU
* 📦 Multi-stop route optimization using Branch & Bound + DP
* 📊 Automated benchmarking for different batch sizes
* 📈 Performance metrics for routing and optimization

---

## 🏗️ System Architecture

```text
                    OpenStreetMap (.osm)
                            │
                            ▼
                     OSM Parser
                            │
                            ▼
                     Dynamic Graph
                            │
            ┌───────────────┴───────────────┐
            ▼                               ▼
     Traffic Updates                Road Closures
            │                               │
            └───────────────┬───────────────┘
                            ▼
              Traffic Connectivity Manager
                            │
                  Connectivity Check
                            │
              Connected ? ─────── No
                    │               │
                   Yes              ▼
                    │          No Route Found
                    ▼
               A* Pathfinding
                    │
                    ▼
         Distance Matrix Generation
                    │
                    ▼
     Branch & Bound + Dynamic Programming
                    │
                    ▼
        Optimal Delivery Route Sequence
```

---

## 🧠 Algorithms Used

| Module               | Algorithm           |
| -------------------- | ------------------- |
| Shortest Path        | A* Search           |
| Heuristic            | Haversine Distance  |
| Dynamic Connectivity | Rollback DSU        |
| Offline Connectivity | Segment Tree        |
| Route Optimization   | Branch & Bound      |
| State Optimization   | Dynamic Programming |
| Graph Representation | Adjacency List      |

---

## ⚙️ Project Structure

```text
.
├── Graph.hpp
├── OSMParser.hpp
├── AStarEngine.hpp
├── DynamicConnectivity.hpp
├── RouteOptimizer.hpp
├── main.cpp
├── map.osm
└── README.md
```

---

## ⚡ Workflow

1. Load OpenStreetMap road network.
2. Construct a weighted dynamic graph.
3. Compute the shortest route using A*.
4. Simulate live traffic congestion.
5. Simulate road closures.
6. Verify connectivity using DSU.
7. Dynamically reroute if a path exists.
8. Build a distance matrix for delivery stops.
9. Compute the optimal delivery sequence using Branch & Bound + DP.
10. Benchmark the routing engine.

---

## 📊 Sample Output

```text
[SYSTEM] Ingesting OpenStreetMap XML Data Format...

[SUCCESS] Ingestion Complete.

[BENCHMARK] Initiating A* Search...

[SUCCESS] Initial Route Resolved.

[TRAFFIC UPDATER]
High congestion detected.

[SUCCESS] Congestion route resolved.

[TRAFFIC UPDATER]
Road closed.

[DYNAMIC CONNECTIVITY]
Destination still connected.

[SUCCESS]
Safely rerouted around closed road.

[BENCHMARK]
Executing Automated Stress Test...
```

---

## 📈 Performance

The project benchmarks:

* Graph construction time
* A* routing latency
* Dynamic rerouting latency
* Branch & Bound optimization time
* Total route distance
* Optimal delivery sequence

Results are printed in CSV format for further analysis.

---

## 💡 Future Improvements

* Live GPS-based traffic integration
* One-way road support from OSM tags
* Parallel route computation
* Real-time traffic API integration
* Interactive map visualization
* Distributed routing engine

---

## 🛠️ Tech Stack

* C++17
* STL
* OpenStreetMap
* Graph Algorithms
* Dynamic Programming
* Branch & Bound
* Disjoint Set Union (Rollback)
* Segment Tree

---

## 👨‍💻 Author

**Yash Dobariya**

If you found this project interesting, feel free to star ⭐ the repository.
