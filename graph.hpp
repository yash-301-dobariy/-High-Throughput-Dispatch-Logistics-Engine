#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>

struct Edge
{
    int to_node;
    double base_distance;
    double traffic_factor;
    bool is_closed = false; // ADDED: closed road flag

    inline double get_travel_time() const
    {
        return base_distance * traffic_factor;
    }
};

struct Node
{
    int id;
    std::string name;
    double latitude;
    double longitude;
};

class DynamicGraph
{
private:
    std::unordered_map<int, std::vector<Edge>> adj_list;
    std::unordered_map<int, Node> nodes;

public:
    void add_node(int id, const std::string &name, double lat, double lon)
    {
        nodes[id] = {id, name, lat, lon};
    }

    void add_edge(int from, int to, double distance)
    {
        adj_list[from].push_back({to, distance, 1.0});
    }

    bool update_traffic(int from, int to, double new_traffic_factor)
    {
        if (adj_list.find(from) == adj_list.end())
            return false;
        for (auto &edge : adj_list[from])
        {
            if (edge.to_node == to)
            {
                edge.traffic_factor = new_traffic_factor;
                return true;
            }
        }
        return false;
    }


    bool close_edge(int from, int to)
    {
        if (adj_list.find(from) == adj_list.end())
            return false;
        for (auto &edge : adj_list[from])
        {
            if (edge.to_node == to)
            {
                edge.is_closed = true;
                return true;
            }
        }
        return false;
    }

    bool open_edge(int from, int to)
    {
        if (adj_list.find(from) == adj_list.end())
            return false;
        for (auto &edge : adj_list[from])
        {
            if (edge.to_node == to)
            {
                edge.is_closed = false;
                return true;
            }
        }
        return false;
    }

    bool has_node(int node_id) const
    {
        return nodes.find(node_id) != nodes.end();
    }

    const std::vector<Edge> &get_outgoing_edges(int node_id) const
    {
        static const std::vector<Edge> empty;

        auto it = adj_list.find(node_id);

        if (it == adj_list.end())
            return empty;

        return it->second;
    }

    const Node &get_node_data(int node_id) const
    {
        return nodes.at(node_id);
    }

    std::vector<int> get_all_node_ids() const
    {
        std::vector<int> ids;
        for (const auto &pair : nodes)
        {
            ids.push_back(pair.first);
        }
        return ids;
    }
};

#endif