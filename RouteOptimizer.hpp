#ifndef ROUTE_OPTIMIZER_HPP
#define ROUTE_OPTIMIZER_HPP

#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <limits>

class RouteOptimizer {
private:
    int num_locations;
    std::vector<std::vector<double>> distance_matrix;
    std::vector<std::vector<double>> memo;
    double global_best_cost;
    std::vector<int> optimal_path;

    double calculate_lower_bound(int current_mask, int current_node) {
        double bound = 0.0;
        double min_out = std::numeric_limits<double>::infinity();
        for (int next = 0; next < num_locations; ++next) {
            if (!(current_mask & (1 << next)) && distance_matrix[current_node][next] < min_out) {
                min_out = distance_matrix[current_node][next];
            }
        }
        if (min_out != std::numeric_limits<double>::infinity()) bound += min_out;

        for (int i = 0; i < num_locations; ++i) {
            if (!(current_mask & (1 << i))) {
                double min_in = std::numeric_limits<double>::infinity();
                for (int j = 0; j < num_locations; ++j) {
                    if (i != j && !(current_mask & (1 << j))) {
                        min_in = std::min(min_in, distance_matrix[j][i]);
                    }
                }
                if (min_in != std::numeric_limits<double>::infinity()) {
                    bound += min_in;
                }
            }
        }
        return bound;
    }

    void search_solve(int mask, int current_node, double current_cost, std::vector<int>& current_path) {
        if (mask == (1 << num_locations) - 1) {
            double final_cost = current_cost + distance_matrix[current_node][0];
            if (final_cost < global_best_cost) {
                global_best_cost = final_cost;
                optimal_path = current_path;
                optimal_path.push_back(0); 
            }
            return;
        }

        double estimated_remaining = calculate_lower_bound(mask, current_node);
        if (current_cost + estimated_remaining >= global_best_cost) {
            return; 
        }

        if (memo[mask][current_node] <= current_cost) {
            return; 
        }
        memo[mask][current_node] = current_cost;

        for (int next_node = 0; next_node < num_locations; ++next_node) {
            if (!(mask & (1 << next_node))) { 
                current_path.push_back(next_node);
                search_solve(
                    mask | (1 << next_node), 
                    next_node, 
                    current_cost + distance_matrix[current_node][next_node], 
                    current_path
                );
                current_path.pop_back(); 
            }
        }
    }

public:
    struct OptimizationResult {
        std::vector<int> sequence;
        double total_distance;
    };

    OptimizationResult compute_optimal_loop(const std::vector<std::vector<double>>& matrix) {
        distance_matrix = matrix;
        num_locations = matrix.size();
        
        memo.assign(1 << num_locations, std::vector<double>(num_locations, std::numeric_limits<double>::infinity()));
        global_best_cost = std::numeric_limits<double>::infinity();
        optimal_path.clear();

        std::vector<int> starting_path = {0};
        search_solve(1, 0, 0.0, starting_path);

        return {optimal_path, global_best_cost};
    }
};

#endif