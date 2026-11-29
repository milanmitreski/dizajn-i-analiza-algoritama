#pragma once

#include <vector>

namespace matf_daa {
    class Graph {
    public:
        Graph(size_t n, bool directed);

        void add_edge(int u, int v);

        std::vector<int> components_after_removal();
    private:
        size_t m_n;
        std::vector<std::vector<int>> m_neighbours;
        bool m_directed;

        void components_after_removal_dfs(int v, std::vector<bool>& visited, std::vector<int>& preorder, int& preorder_count, std::vector<int>& lowlink, std::vector<int>& dfs_parent, std::vector<int>& components);
    };
}
