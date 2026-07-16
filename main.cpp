#include <algorithm>
#include <random>
#include "Graph.hpp"
#include "OSMParser.hpp"
#include "AStarEngine.hpp"
#include "DynamicConnectivity.hpp"
#include "RouteOptimizer.hpp"
#include <chrono>
#include <iomanip>

int main() {
    std::cout << "=========================================================" << std::endl;
    std::cout << "       HIGH-THROUGHPUT DISPATCH LOGISTICS ENGINE         " << std::endl;
    std::cout << "=========================================================" << std::endl << std::endl;

    DynamicGraph city;
    
    // PHASE 1: INGESTION PIPELINE
    auto start_parse = std::chrono::high_resolution_clock::now();
    if (!OSMParser::load_graph(city, "map.osm")) {
        return 1;
    }
    auto end_parse = std::chrono::high_resolution_clock::now();
    std::cout << "[METRIC] Parse & Build Ingestion Runtime: "
              << std::chrono::duration_cast<std::chrono::milliseconds>(end_parse - start_parse).count() << " ms\n\n";

    std::vector<int> node_pool = city.get_all_node_ids();
    if (node_pool.size() < 4) {
        std::cerr << "[CRITICAL ERROR] Insufficient node pool capacity.\n";
        return 1;
    }

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 g(seed);
    std::shuffle(node_pool.begin(), node_pool.end(), g);

    int start_node = node_pool[0];
    int end_node = node_pool[node_pool.size() - 1];

    // PHASE 2: ROUTING EVALUATION WITH LIVE TRAFFIC UPDATE
    std::cout << "[BENCHMARK] Initiating A* Search Execution Path...\n";
    auto start_routing = std::chrono::high_resolution_clock::now();
    AStarEngine::RoutingResult routing = AStarEngine::find_path(city, start_node, end_node);
    auto end_routing = std::chrono::high_resolution_clock::now();

    if (routing.path.empty()) {
        std::cout << "[WARN] Infinite cost threshold met; no topological traversal path found.\n";
    } else {
        std::cout << "[SUCCESS] Initial Route Resolved.\n";
        std::cout << "  -> Travel Cost Index: " << routing.total_time << " hours\n";

        // SIMULATING TRAFFIC MANAGER EVENTS:
        if (routing.path.size() > 2) {
            int road_from = routing.path[0];
            int road_to = routing.path[1];

            // 1. Update Traffic Factor (Congestion)
            std::cout << "\n[TRAFFIC UPDATER] High congestion detected on segment (" << road_from << " -> " << road_to << "). Setting factor to 5.0x...\n";
            city.update_traffic(road_from, road_to, 5.0);

            AStarEngine::RoutingResult routing_traffic = AStarEngine::find_path(city, start_node, end_node);
            std::cout << "[SUCCESS] Congestion route resolved. New travel time: " << routing_traffic.total_time << " hours\n";

            // 2. Simulate Road Closure & Dynamic Connectivity Synchronization
            std::cout << "\n[TRAFFIC UPDATER] Accident occurred! Closing road segment (" << road_from << " -> " << road_to << ") completely...\n";
            city.close_edge(road_from, road_to);

            // Sync with DSU
            TrafficConnectivityManager conn_manager(city);
            conn_manager.synchronize(city);

            // Check connectivity using DSU first
            if (!conn_manager.is_connected(start_node, end_node)) {
                std::cout << "[DYNAMIC CONNECTIVITY] WARNING: DSU reports destinations are mathematically DISCONNECTED.\n";
            } else {
                std::cout << "[DYNAMIC CONNECTIVITY] DSU reports target remains connected. Rerouting...\n";
                AStarEngine::RoutingResult routing_closed = AStarEngine::find_path(city, start_node, end_node);
                std::cout << "[SUCCESS] Safely rerouted around the closed road! New travel time: " << routing_closed.total_time << " hours\n";
            }
        }
    }

    // PHASE 3: TIMELINE DYNAMIC CONNECTIVITY RECOGNITION (UNTOUCHED)
    std::cout << "\n[BENCHMARK] Executing Offline Dynamic Connectivity Timeline Traversal...\n";
    int virtual_nodes_count = 100; 
    DsuWithRollback dsu(virtual_nodes_count);
    ConnectivitySegmentTree timeline(8);

    timeline.add_edge_lifetime(0, 4, 10, 20);
    timeline.add_edge_lifetime(2, 6, 20, 30);
    timeline.add_edge_lifetime(4, 7, 30, 40);

    timeline.execute_timeline_traversal(1, 0, 7, dsu);

    // PHASE 4: AUTOMATED BENCHMARKING SUITE (UNTOUCHED)
    std::cout << "\n[BENCHMARK] Executing Automated Stress Test (CSV Output)...\n";
    std::cout << "Batch_Size, Nodes_Parsed, A_Star_Time_ms, TSP_Latency_us, Total_Distance_km, Optimal_Sequence\n";
    std::vector<int> test_sizes = {5, 10, 12, 15, 18, 20}; 
    
    for (int current_batch : test_sizes) {
        int batch_size = current_batch;
        std::vector<std::vector<double>> cost_matrix(batch_size, std::vector<double>(batch_size, 0.0));
        
        std::vector<int> delivery_stops;
        int base_node = -1;
        for (int node : node_pool) {
            if (city.get_outgoing_edges(node).size() >= 3) { 
                base_node = node;
                delivery_stops.push_back(base_node);
                break;
            }
        }

        for (int node : node_pool) {
            if (delivery_stops.size() == batch_size) break;
            if (node == base_node) continue;
            if (!AStarEngine::find_path(city, base_node, node).path.empty() && 
                !AStarEngine::find_path(city, node, base_node).path.empty()) {
                delivery_stops.push_back(node);
            }
        }

        auto start_astar = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < batch_size; ++i) {
            for (int j = 0; j < batch_size; ++j) {
                if (i == j) {
                    cost_matrix[i][j] = 0.0;
                } else {
                    AStarEngine::RoutingResult pair_route = AStarEngine::find_path(city, delivery_stops[i], delivery_stops[j]);
                    cost_matrix[i][j] = pair_route.path.empty() ? 1e9 : pair_route.total_time; 
                }
            }
        }
        auto end_astar = std::chrono::high_resolution_clock::now();
        long long astar_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_astar - start_astar).count();

        RouteOptimizer optimizer;
        auto start_opt = std::chrono::high_resolution_clock::now();
        RouteOptimizer::OptimizationResult loop_res = optimizer.compute_optimal_loop(cost_matrix);
        auto end_opt = std::chrono::high_resolution_clock::now();
        long long tsp_time_us = std::chrono::duration_cast<std::chrono::microseconds>(end_opt - start_opt).count();

        std::string sequence_str = "\"";
        for (size_t i = 0; i < loop_res.sequence.size(); ++i) {
            sequence_str += std::to_string(loop_res.sequence[i]);
            if (i != loop_res.sequence.size() - 1) {
                sequence_str += " -> ";
            }
        }
        sequence_str += "\"";

        std::cout << batch_size << ", " 
                  << node_pool.size() << ", " 
                  << astar_time_ms << ", " 
                  << tsp_time_us << ", " 
                  << loop_res.total_distance << ", "
                  << sequence_str << "\n";                  
    }
    
    std::cout << "\n=========================================================\n";
    return 0;
}