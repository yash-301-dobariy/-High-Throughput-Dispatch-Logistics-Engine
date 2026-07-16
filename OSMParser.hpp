#ifndef OSM_PARSER_HPP
#define OSM_PARSER_HPP

#include "Graph.hpp"
#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <cmath>
#include <unordered_map>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class OSMParser {
private:
    static std::string extract_attribute(const std::string& line, const std::string& attr) {
        size_t pos = line.find(attr + "=\"");
        if (pos == std::string::npos) return "";
        pos += attr.length() + 2;
        size_t end_pos = line.find("\"", pos);
        return line.substr(pos, end_pos - pos);
    }

    static double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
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

public:
    static bool load_graph(DynamicGraph& graph, const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "[ERROR] Could not open " << filename << "\n";
            return false;
        }

        std::string line;

        // NEW: Maps original OSM IDs to compact internal IDs
        std::unordered_map<long long, int> id_mapping;
        int next_internal_id = 0;

        std::vector<int> current_way_nodes;
        bool in_way = false;
        int nodes_loaded = 0;
        int edges_loaded = 0;

        std::cout << "[SYSTEM] Ingesting OpenStreetMap XML Data Format..." << std::endl;

        while (std::getline(file, line)) {

            if (line.find("<node") != std::string::npos) {

                std::string id_str = extract_attribute(line, "id");
                std::string lat_str = extract_attribute(line, "lat");
                std::string lon_str = extract_attribute(line, "lon");

                if (!id_str.empty() && !lat_str.empty() && !lon_str.empty()) {

                    long long raw_id = std::stoll(id_str);

                    // NEW: Assign a unique internal ID
                    if (id_mapping.find(raw_id) == id_mapping.end()) {
                        id_mapping[raw_id] = next_internal_id++;
                    }

                    int id = id_mapping[raw_id];

                    double lat = std::stod(lat_str);
                    double lon = std::stod(lon_str);

                    graph.add_node(id, "Node_" + std::to_string(id), lat, lon);
                    nodes_loaded++;

                    if (nodes_loaded % 5000 == 0) {
                        std::cout << "  ...processed "
                                  << nodes_loaded
                                  << " intersections..."
                                  << std::endl;
                    }
                }
            }

            else if (line.find("<way") != std::string::npos) {

                in_way = true;
                current_way_nodes.clear();
            }

            else if (in_way && line.find("<nd ref=") != std::string::npos) {

                std::string ref_str = extract_attribute(line, "ref");

                if (!ref_str.empty()) {

                    long long raw_ref = std::stoll(ref_str);

                    // NEW: Convert OSM ID to internal ID
                    auto it = id_mapping.find(raw_ref);

                    if (it != id_mapping.end()) {
                        current_way_nodes.push_back(it->second);
                    }
                }
            }

            else if (in_way && line.find("</way>") != std::string::npos) {

                in_way = false;

                for (size_t i = 0; i + 1 < current_way_nodes.size(); ++i) {

                    int u = current_way_nodes[i];
                    int v = current_way_nodes[i + 1];

                    if (graph.has_node(u) && graph.has_node(v)) {

                        const Node& node_u = graph.get_node_data(u);
                        const Node& node_v = graph.get_node_data(v);

                        double dist = calculate_distance(
                            node_u.latitude,
                            node_u.longitude,
                            node_v.latitude,
                            node_v.longitude
                        );

                        graph.add_edge(u, v, dist);
                        graph.add_edge(v, u, dist);

                        edges_loaded += 2;
                    }
                }
            }
        }

        std::cout << "[SUCCESS] Ingestion Complete. Mapped "
                  << nodes_loaded
                  << " vertices and "
                  << edges_loaded
                  << " directed edges.\n";

        return true;
    }
};
#endif