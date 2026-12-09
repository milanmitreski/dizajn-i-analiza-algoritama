#include "weighted_graph.hpp"

#include <vector>
#include <climits>
#include <queue>
#include <stdexcept>

namespace matf_daa {
    WeightedGraph::WeightedGraph(int n, bool directed): m_n(n), m_neighbours(n), m_directed(directed) {}

    void WeightedGraph::add_edge(int u, int v, int weight) {
        m_neighbours[u].emplace_back(v, weight);
        if(!m_directed) {
            m_neighbours[v].emplace_back(u, weight);
        }
    }

    int WeightedGraph::size() {
        return this->m_n;
    }

    std::vector<int> WeightedGraph::dijkstra(int source) {
        std::vector<bool> visited(this->m_n, false);
        std::vector<int> distances(this->m_n, INT_MAX / 2);
        std::vector<int> parents(this->m_n, -1);

        std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> heap;

        distances[source] = 0;
        heap.emplace(0, source);

        while(!heap.empty()) {
            int v = heap.top().second;
            heap.pop();

            if(visited[v]) {
                continue;
            }
            visited[v] = true;

            for(auto [u, weight] : this->m_neighbours[v]) {
                if(weight < 0) {
                    throw std::invalid_argument("dijkstra: negative edge weights are not supported");
                }

                if(!visited[u] && distances[v] + weight < distances[u]) {
                    distances[u] = distances[v] + weight;
                    parents[u] = v;
                    heap.emplace(distances[u], u);
                }
            }
        }

        return distances;
    }
}
