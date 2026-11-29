#include "graph.hpp"

#include <vector>
#include <stdexcept>

namespace matf_daa {
    Graph::Graph(size_t n, bool directed) : m_n(n), m_neighbours(n), m_directed(directed) {}

    void Graph::add_edge(int u, int v) {
        m_neighbours[u].push_back(v);
        if(!m_directed) {
            m_neighbours[v].push_back(u);
        }
    }

    // Naredne dve funkcije predstavljaju blagu izmenu funkcija za odredjivanje artikulacionih tacaka
    std::vector<int> Graph::components_after_removal() {
        if(m_directed) {
            throw std::invalid_argument("components_after_removal: only undirected graphs are supported");
        }

        std::vector<bool> visited(m_n, false);
        std::vector<int> preorder(m_n);
        std::vector<int> lowlink(m_n);
        std::vector<int> dfs_parent(m_n, -1);
        std::vector<int> components(m_n, 0);
        int preorder_count = 0;

        components_after_removal_dfs(0, visited, preorder, preorder_count, lowlink, dfs_parent, components);

        for(int v = 1; v < static_cast<int>(m_n); v++) {
            components[v]++; // deo grafa iznad v (cvor 0 je koren)
        }

        return components;
    }

    void Graph::components_after_removal_dfs(int v, std::vector<bool>& visited, std::vector<int>& preorder, int& preorder_count, std::vector<int>& lowlink, std::vector<int>& dfs_parent, std::vector<int>& components) {
        visited[v] = true;
        preorder[v] = preorder_count++;
        lowlink[v] = preorder[v];

        for(int u : m_neighbours[v]) {
            if(visited[u]) {
                if(u != dfs_parent[v] && preorder[u] < lowlink[v]) {
                    lowlink[v] = preorder[u];
                }
            } else {
                dfs_parent[u] = v;
                components_after_removal_dfs(u, visited, preorder, preorder_count, lowlink, dfs_parent, components);

                if(lowlink[u] < lowlink[v]) {
                    lowlink[v] = lowlink[u];
                }

                if(lowlink[u] >= preorder[v]) {
                    components[v]++;
                }
            }
        }
    }
}
