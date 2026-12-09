#pragma once

#include <vector>
#include <stack>

namespace matf_daa {
    class Graph {
    public:
        Graph(int n, bool directed);
        void add_edge(int u, int v);
        int size();

        enum TopSort { Kahn, DFS };
        enum SCC { Tarjan, Kosaraju };

        int in_degree(int v);
        int out_degree(int v);
        
        void dfs();
        void bfs();
        
        std::vector<int> top_sort(TopSort type);
        
        std::vector<std::pair<int, int>> bridges();
        std::vector<int> cut_vertices();

        std::vector<int> scc(SCC type);

        // problem03_semiconnectedness
        bool semiconnected();
        Graph condensed(std::vector<int>& components);


    private:
        int m_n;
        std::vector<std::vector<int>> m_neighbours;
        bool m_directed;

        void dfs(int v, std::vector<bool>& visited);
        
        std::vector<int> top_sort_kahn();
        std::vector<int> top_sort_dfs();
        void top_sort_dfs(int v, std::vector<bool>& visited, std::vector<int>& top_sort);
        
        void bridges_tarjan_dfs(int v, std::vector<bool>& visited, std::vector<int>& preorder, int& preorder_count, std::vector<int>& lowlink, std::vector<int>& dfs_parent, std::vector<std::pair<int, int>>& bridges);
        void cut_vertices_tarjan_dfs(int v, std::vector<bool>& visited, std::vector<int>& preorder, int& preorder_count, std::vector<int>& lowlink, std::vector<int>& dfs_parent, std::vector<int>& cut_vertices);

        std::vector<int> scc_tarjan();
        void scc_tarjan_dfs(int v, std::vector<int>& components, int& component_no, std::vector<int>& preorder, int& preorder_count, std::vector<int>& lowlink, std::stack<int>& component_vertices, std::vector<bool>& on_stack);

        std::vector<int> scc_kosaraju();
        std::vector<std::vector<int>> transposed_neighbours();
        void scc_kosaraju_dfs(int v, std::vector<int>& components, int component_no, const std::vector<std::vector<int>>& transposed_neighbours);
        
        bool semiconnected_condensed();
    };
}