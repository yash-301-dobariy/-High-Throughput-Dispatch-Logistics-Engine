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
    
    // Fallback Mock Data generation if file map.osm is not immediately provided
    // std::ofstream check_file("map.osm");
    // if (check_file) {
    //     check_file << "<osm>\n"
    //                << "  <node id=\"100001\" lat=\"28.6139\" lon=\"77.2090\"/>\n"
    //                << "  <node id=\"100002\" lat=\"28.6219\" lon=\"77.2778\"/>\n"
    //                << "  <node id=\"100003\" lat=\"28.5355\" lon=\"77.2410\"/>\n"
    //                << "  <node id=\"100004\" lat=\"28.5414\" lon=\"77.3400\"/>\n"
    //                << "  <way id=\"991\">\n"
    //                << "    <nd ref=\"100001\"/>\n"
    //                << "    <nd ref=\"100002\"/>\n"
    //                << "    <nd ref=\"100004\"/>\n"
    //                << "  </way>\n"
    //                << "  <way id=\"992\">\n"
    //                << "    <nd ref=\"100001\"/>\n"
    //                << "    <nd ref=\"100003\"/>\n"
    //                << "    <nd ref=\"100004\"/>\n"
    //                << "  </way>\n"
    //                << "</osm>\n";
    //     check_file.close();
    // }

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
// THE BULLETPROOF RANDOMIZER: Seed with the system clock
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 g(seed);
    std::shuffle(node_pool.begin(), node_pool.end(), g);

    int start_node = node_pool[0];
    int end_node = node_pool[node_pool.size() - 1];

    // PHASE 2: ROUTING EVALUATION
    std::cout << "[BENCHMARK] Initiating A* Search Execution Path...\n";
    auto start_routing = std::chrono::high_resolution_clock::now();
    AStarEngine::RoutingResult routing = AStarEngine::find_path(city, start_node, end_node);
    auto end_routing = std::chrono::high_resolution_clock::now();

    if (routing.path.empty()) {
        std::cout << "[WARN] Infinite cost threshold met; no topological traversal path found.\n";
    } else {
        std::cout << "[SUCCESS] Route Resolved.\n";
        std::cout << "  -> Total Microlatency Time: " 
                  << std::chrono::duration_cast<std::chrono::microseconds>(end_routing - start_routing).count() << " microseconds\n";
        std::cout << "  -> Evaluated Vertices: " << routing.nodes_explored << "\n";
        std::cout << "  -> Travel Cost Index: " << routing.total_time << " hours\n";
    }

    // PHASE 3: TIMELINE DYNAMIC CONNECTIVITY RECOGNITION
    std::cout << "\n[BENCHMARK] Executing Offline Dynamic Connectivity Timeline Traversal...\n";
    int virtual_nodes_count = 100; 
    DsuWithRollback dsu(virtual_nodes_count);
    ConnectivitySegmentTree timeline(8); // 8-unit discrete temporal timeline

    // Inject temporary edge life horizons
    // Inject temporary edge life horizons
    timeline.add_edge_lifetime(0, 4, 10, 20);
    timeline.add_edge_lifetime(2, 6, 20, 30);
    timeline.add_edge_lifetime(4, 7, 30, 40);

    timeline.execute_timeline_traversal(1, 0, 7, dsu);

    // PHASE 4: COMBINATORIAL MULTI-STOP BATCH OPTIMIZATION
    // std::cout << "\n[BENCHMARK] Executing Combinatorial DP-Branch-and-Bound Sequence Matrix...\n";
    // int batch_size = 4;
    // std::vector<std::vector<double>> cost_matrix(batch_size, std::vector<double>(batch_size, 0.0));
    
    // // Mock dense intersection costs across batch distribution targets
    // cost_matrix[0] = {0.0, 2.1, 4.5, 3.2};
    // cost_matrix[1] = {1.8, 0.0, 2.5, 5.1};
    // cost_matrix[2] = {4.2, 2.3, 0.0, 1.4};
    // cost_matrix[3] = {3.1, 4.8, 1.2, 0.0};

   // int batch_size = 20; // Let's route 5 real intersections
    // std::cout << "\n[BENCHMARK] Dynamically Building " << batch_size << "x" << batch_size << " Cost Matrix via A*...\n";
    // PHASE 4: AUTOMATED BENCHMARKING SUITE
    std::cout << "\n[BENCHMARK] Executing Automated Stress Test (CSV Output)...\n";
    std::cout << "Batch_Size, Nodes_Parsed, A_Star_Time_ms, TSP_Latency_us, Total_Distance_km, Optimal_Sequence\n";
    // Test sizes from 5 up to 20 stops
    std::vector<int> test_sizes = {5, 10, 12, 15, 18, 20}; 
    
    for (int current_batch : test_sizes) {
        int batch_size = current_batch;
        std::vector<std::vector<double>> cost_matrix(batch_size, std::vector<double>(batch_size, 0.0));
        
        // Select real intersections by mathematically proving they are connected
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

        // TIMER START: A* Matrix Building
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

        // TIMER START: Branch and Bound TSP Optimization
        RouteOptimizer optimizer;
        auto start_opt = std::chrono::high_resolution_clock::now();
        RouteOptimizer::OptimizationResult loop_res = optimizer.compute_optimal_loop(cost_matrix);
        auto end_opt = std::chrono::high_resolution_clock::now();
        long long tsp_time_us = std::chrono::duration_cast<std::chrono::microseconds>(end_opt - start_opt).count();


        // Format the sequence string so it doesn't break the CSV format
        std::string sequence_str = "\"";
        for (size_t i = 0; i < loop_res.sequence.size(); ++i) {
            sequence_str += std::to_string(loop_res.sequence[i]);
            if (i != loop_res.sequence.size() - 1) {
                sequence_str += " -> ";
            }
        }
        sequence_str += "\"";

        // CSV PRINT ROW
        std::cout << batch_size << ", " 
                  << node_pool.size() << ", " 
                  << astar_time_ms << ", " 
                  << tsp_time_us << ", " 
                  << loop_res.total_distance << ", "
                  << sequence_str << "\n";                  
    } // End of the stress test loop
    
    std::cout << "\n=========================================================\n";
    return 0;
}