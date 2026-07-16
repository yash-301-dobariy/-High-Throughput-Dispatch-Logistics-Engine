#ifndef ASTAR_ENGINE_HPP
#define ASTAR_ENGINE_HPP

#include "Graph.hpp"
#include <queue>
#include <unordered_map>
#include <cmath>
#include <limits>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class AStarEngine {
private:
    static double calculate_haversine(double lat1, double lon1, double lat2, double lon2) {
        const double R = 6371.0;
        double dLat = (lat2 - lat1) * M_PI / 180.0;
        double dLon = (lon2 - lon1) * M_PI / 180.0;
        lat1 = lat1 * M_PI / 180.0;
        lat2 = lat2 * M_PI / 180.0;

        double a = sin(dLat / 2) * sin(dLat / 2) +
                   sin(dLon / 2) * sin(dLon / 2) * cos(lat1) * cos(lat2);
        double c = 2 * atan2(sqrt(a), sqrt(1 - a));
        return R * c;
    }

    struct AStarNode {
        int id;
        double f_score;
        bool operator>(const AStarNode& other) const {
            return f_score > other.f_score;
        }
    };

public:
    struct RoutingResult {
        std::vector<int> path;
        double total_time;
        int nodes_explored;
    };

    static RoutingResult find_path(DynamicGraph& graph, int start_id, int target_id) {
        std::unordered_map<int, double> g_score;
        std::unordered_map<int, int> parent_map;
        std::priority_queue<AStarNode, std::vector<AStarNode>, std::greater<AStarNode>> open_set;
        std::unordered_map<int, bool> closed_set;

        if (!graph.has_node(start_id) || !graph.has_node(target_id)) {
            return {{}, std::numeric_limits<double>::infinity(), 0};
        }

        const Node& target_node = graph.get_node_data(target_id);
        g_score[start_id] = 0.0;
        
        double initial_h = calculate_haversine(
            graph.get_node_data(start_id).latitude, graph.get_node_data(start_id).longitude,
            target_node.latitude, target_node.longitude
        );
        open_set.push({start_id, initial_h});

        int nodes_explored = 0;

        while (!open_set.empty()) {
            int current = open_set.top().id;
            open_set.pop();

            if (closed_set[current]) continue;
            closed_set[current] = true;
            nodes_explored++;

            if (current == target_id) {
                std::vector<int> path;
                int curr_node = target_id;
                while (curr_node != start_id) {
                    path.push_back(curr_node);
                    curr_node = parent_map[curr_node];
                }
                path.push_back(start_id);
                std::reverse(path.begin(), path.end());
                return {path, g_score[target_id], nodes_explored};
            }

            for (const auto& edge : graph.get_outgoing_edges(current)) {
                if (edge.is_closed) continue; // ADDED: bypass closed roads
                if (closed_set[edge.to_node]) continue;

                double tentative_g = g_score[current] + edge.get_travel_time();

                if (g_score.find(edge.to_node) == g_score.end() || tentative_g < g_score[edge.to_node]) {
                    parent_map[edge.to_node] = current;
                    g_score[edge.to_node] = tentative_g;

                    const Node& neighbor = graph.get_node_data(edge.to_node);
                    double h_score = calculate_haversine(
                        neighbor.latitude, neighbor.longitude,
                        target_node.latitude, target_node.longitude
                    );

                    open_set.push({edge.to_node, tentative_g + h_score});
                }
            }
        }
        return {{}, std::numeric_limits<double>::infinity(), nodes_explored};
    }
};

#endif