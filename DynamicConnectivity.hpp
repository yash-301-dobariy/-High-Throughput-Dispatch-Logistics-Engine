#ifndef DYNAMIC_CONNECTIVITY_HPP
#define DYNAMIC_CONNECTIVITY_HPP

#include <vector>
#include <stack>
#include <iostream>
#include <utility>

class DsuWithRollback {
private:
    std::vector<int> parent;
    std::vector<int> size;
    
    struct OpaqueModification {
        int u;
        int parent_u;
        int v;
        int size_v;
    };
    
    std::stack<OpaqueModification> history;
    int components;

public:
    DsuWithRollback(int n) {
        parent.resize(n);
        size.assign(n, 1);
        for (int i = 0; i < n; ++i) parent[i] = i;
        components = n;
    }

    int find_root(int curr) {
        while (curr != parent[curr]) {
            curr = parent[curr];
        }
        return curr;
    }

    bool unite(int u, int v) {
        int root_u = find_root(u);
        int root_v = find_root(v);

        if (root_u == root_v) return false;

        if (size[root_u] > size[root_v]) {
            std::swap(root_u, root_v);
        }

        history.push({root_u, parent[root_u], root_v, size[root_v]});
        parent[root_u] = root_v;
        size[root_v] += size[root_u];
        components--;
        return true;
    }

    void rollback() {
        if (history.empty()) return;
        OpaqueModification mod = history.top();
        history.pop();
        parent[mod.u] = mod.parent_u;
        size[mod.v] = mod.size_v;
        components++;
    }

    int get_component_count() const {
        return components;
    }
};

class ConnectivitySegmentTree {
private:
    int time_bound;
    std::vector<std::vector<std::pair<int, int>>> tree;

    void insert_edge_util(int node, int start, int end, int l, int r, std::pair<int, int> edge) {
        if (l > end || r < start) return;
        if (start >= l && end <= r) {
            tree[node].push_back(edge);
            return;
        }
        int mid = (start + end) / 2;
        insert_edge_util(2 * node, start, mid, l, r, edge);
        insert_edge_util(2 * node + 1, mid + 1, end, l, r, edge);
    }

public:
    ConnectivitySegmentTree(int total_time_slots) {
        time_bound = total_time_slots;
        tree.resize(4 * time_bound);
    }

    void add_edge_lifetime(int start_time, int end_time, int u, int v) {
        if (start_time > end_time) return;
        insert_edge_util(1, 0, time_bound - 1, start_time, end_time, {u, v});
    }

    void execute_timeline_traversal(int node, int start, int end, DsuWithRollback& dsu) {
        int operations_performed = 0;

        for (const auto& edge : tree[node]) {
            if (dsu.unite(edge.first, edge.second)) {
                operations_performed++;
            }
        }

        if (start == end) {
            std::cout << "[TIMELINE TICK " << start << "] Active Isolated Component Domains: " 
                      << dsu.get_component_count() << "\n";
        } else {
            int mid = (start + end) / 2;
            execute_timeline_traversal(2 * node, start, mid, dsu);
            execute_timeline_traversal(2 * node + 1, mid + 1, end, dsu);
        }

        while (operations_performed > 0) {
            dsu.rollback();
            operations_performed--;
        }
    }
};

#endif