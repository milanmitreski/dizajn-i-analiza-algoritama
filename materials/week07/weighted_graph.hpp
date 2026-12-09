#pragma once

#include <vector>

namespace matf_daa {
    class WeightedGraph {
    public:
        WeightedGraph(int n, bool directed);
        void add_edge(int u, int v, int weight);
        int size();

        std::vector<int> dijkstra(int source);

    private:
        int m_n;
        std::vector<std::vector<std::pair<int, int>>> m_neighbours;
        bool m_directed;
    };
}
