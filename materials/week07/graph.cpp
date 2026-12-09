#include "graph.hpp"

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <stdexcept>

namespace matf_daa {
    Graph::Graph(int n, bool directed): m_n(n), m_neighbours(n), m_directed(directed) {}

    void Graph::add_edge(int u, int v) {
        m_neighbours[u].push_back(v);
        if(!m_directed) {
            m_neighbours[v].push_back(u);
        }
    }

    int Graph::size() {
        return this->m_n;
    }

    int Graph::in_degree(int v) {
        if(!m_directed)
            return out_degree(v);
        
        int v_in_degree = 0;

        for(std::vector<int>& neigh : m_neighbours) {
            if(find(neigh.begin(), neigh.end(), v) != neigh.end())
                v_in_degree++;
        }

        return v_in_degree;
    }

    int Graph::out_degree(int v) {
        return m_neighbours[v].size();
    }

    void Graph::dfs() {
        std::vector<bool> visited(m_n, false);

        for(int i = 0; i < m_n; i++) {
            if(!visited[i]) {
                dfs(i, visited);
            }
        }
    }

    void Graph::dfs(int v, std::vector<bool>& visited) {
        visited[v] = true;
        for(int u : m_neighbours[v]) {
            if(!visited[u])
                dfs(u, visited);
        }
    }

    void Graph::bfs() {
        std::queue<int> bfs_queue;
        std::vector<bool> visited(m_n, false);
        int v;

        for(int i = 0; i < m_n; i++) {
            if(visited[i])
                continue;

            visited[i] = true;
            bfs_queue.push(i);

            while(!bfs_queue.empty()) {
                v = bfs_queue.front();
                bfs_queue.pop();

                for(int u : m_neighbours[v]) {
                    if(!visited[u]) {
                        visited[u] = true;
                        bfs_queue.push(u);
                    }
                }
            }
        }
    }

    std::vector<int> Graph::top_sort(TopSort type) {
        if(!this->m_directed) {
            throw std::invalid_argument("top_sort: only directed graphs can be sorted topologically");
        }

        switch (type)
        {
        case TopSort::Kahn:
            return top_sort_kahn();
        case TopSort::DFS:
            return top_sort_dfs();
        }
    }

    std::vector<int> Graph::top_sort_kahn() {
        std::vector<int> in_degrees(this->m_n, 0);
        std::vector<int> top_sort;
        int visited = 0;

        for(int i = 0; i < this->m_n; i++) {
            for(int neighbour : this->m_neighbours[i]) {
                in_degrees[neighbour]++;
            }
        }

        std::queue<int> zero_in_degree;

        for(int i = 0; i < this->m_n; i++) {
            if(in_degrees[i] == 0) {
                zero_in_degree.push(i);
            }
        }

        while(!zero_in_degree.empty()) {
            int v = zero_in_degree.front();
            zero_in_degree.pop();

            top_sort.push_back(v);
            visited++;

            for(int u : this->m_neighbours[v]) {
                in_degrees[u]--;
                if(in_degrees[u] == 0) {
                    zero_in_degree.push(u);
                }
            }
        }

        if(visited != this->m_n) {
            throw std::invalid_argument("top_sort: only directed acyclic graphs can be sorted topologically");
        }

        return top_sort;
    }
    
    std::vector<int> Graph::top_sort_dfs() {
        std::vector<bool> visited(this->m_n, false);
        std::vector<int> top_sort;

        for(int i = 0; i < this->m_n; i++) {
            if(!visited[i]) {
                top_sort_dfs(i, visited, top_sort);
            }
        }

        std::reverse(top_sort.begin(), top_sort.end());

        return top_sort;
    }

    void Graph::top_sort_dfs(int v, std::vector<bool>& visited, std::vector<int>& top_sort) {
        visited[v] = true;

        for(int u : this->m_neighbours[v]) {
            if(!visited[u]) {
                top_sort_dfs(u, visited, top_sort);
            }
        }

        top_sort.push_back(v);
    }
    
    std::vector<std::pair<int, int>> Graph::bridges() {
        if(this->m_directed) {
            throw std::invalid_argument("bridges: only undirected graphs are supported");
        }

        std::vector<bool> visited(this->m_n, false);
        std::vector<int> preorder(this->m_n);
        std::vector<int> lowlink(this->m_n);
        std::vector<int> dfs_parent(this->m_n, -1);
        std::vector<std::pair<int, int>> bridges;
        int preorder_count = 0;

        bridges_tarjan_dfs(0, visited, preorder, preorder_count, lowlink, dfs_parent, bridges);

        return bridges;
    }

    void Graph::bridges_tarjan_dfs(int v, std::vector<bool>& visited, std::vector<int>& preorder, int& preorder_count, std::vector<int>& lowlink, std::vector<int>& dfs_parent, std::vector<std::pair<int, int>>& bridges) {
        visited[v] = true;
        preorder[v] = preorder_count++;
        lowlink[v] = preorder[v];

        for(int u : this->m_neighbours[v]) {
            if(visited[u]) {
                if(u != dfs_parent[v] && preorder[u] < lowlink[v]) {
                    lowlink[v] = preorder[u];
                }
            } else {
                dfs_parent[u] = v;
                bridges_tarjan_dfs(u, visited, preorder, preorder_count, lowlink, dfs_parent, bridges);

                if(lowlink[u] < lowlink[v]) {
                    lowlink[v] = lowlink[u];
                }

                if(lowlink[u] > preorder[v]) {
                    bridges.emplace_back(v, u);
                }
            }
        }
    }
    
    std::vector<int> Graph::cut_vertices() {
        if(this->m_directed) {
            throw std::invalid_argument("cut_vertices: only undirected graphs are supported");
        }

        std::vector<bool> visited(this->m_n, false);
        std::vector<int> preorder(this->m_n);
        std::vector<int> lowlink(this->m_n);
        std::vector<int> dfs_parent(this->m_n, -1);
        std::vector<int> cut_vertices;
        int preorder_count = 0;

        cut_vertices_tarjan_dfs(0, visited, preorder, preorder_count, lowlink, dfs_parent, cut_vertices);

        return cut_vertices;
    }

    void Graph::cut_vertices_tarjan_dfs(int v, std::vector<bool>& visited, std::vector<int>& preorder, int& preorder_count, std::vector<int>& lowlink, std::vector<int>& dfs_parent, std::vector<int>& cut_vertices) {
        visited[v] = true;
        preorder[v] = preorder_count++;
        lowlink[v] = preorder[v];

        int child_no = 0;

        for(int u : this->m_neighbours[v]) {
            if(visited[u]) {
                if(u != dfs_parent[v] && preorder[u] < lowlink[v]) {
                    lowlink[v] = preorder[u];
                }
            } else { // !visited[u]
                child_no++;
                dfs_parent[u] = v;
                cut_vertices_tarjan_dfs(u, visited, preorder, preorder_count, lowlink, dfs_parent, cut_vertices);

                if(lowlink[u] < lowlink[v]) {
                    lowlink[v] = lowlink[u];
                }

                if(dfs_parent[v] != -1 && lowlink[u] >= preorder[v]) {
                    cut_vertices.push_back(v);
                }
            }
        }

        if(dfs_parent[v] == -1 && child_no > 1) {
            cut_vertices.push_back(v);
        }
    }

    std::vector<int> Graph::scc(SCC type) {
        if(!this->m_directed) {
            throw std::invalid_argument("scc: only directed graphs are supported");
        }

        switch (type)
        {
        case SCC::Tarjan:
            return scc_tarjan();
        case SCC::Kosaraju:
            return scc_kosaraju();
        }
    }

    std::vector<int> Graph::scc_tarjan() {
        std::vector<int> components(this->m_n, -1);
        int component_no = 0;
        std::vector<int> preorder(this->m_n, -1);
        int preorder_count = 0;
        std::vector<int> lowlink(this->m_n);
        std::stack<int> component_vertices;
        std::vector<bool> on_stack(this->m_n, false);

        for(int i = 0; i < this->m_n; i++) {
            if(preorder[i] == -1) {
                scc_tarjan_dfs(i, components, component_no, preorder, preorder_count, lowlink, component_vertices, on_stack);
            }
        }

        return components;
    }

    void Graph::scc_tarjan_dfs(int v, std::vector<int>& components, int& component_no, std::vector<int>& preorder, int& preorder_count, std::vector<int>& lowlink, std::stack<int>& component_vertices, std::vector<bool>& on_stack) {
        preorder[v] = preorder_count++;
        lowlink[v] = preorder[v];
        component_vertices.push(v);
        on_stack[v] = true;

        for(int u : this->m_neighbours[v]) {
            if(preorder[u] == -1) {
                scc_tarjan_dfs(u, components, component_no, preorder, preorder_count, lowlink, component_vertices, on_stack);

                if(lowlink[u] < lowlink[v]) {
                    lowlink[v] = lowlink[u];
                }
            } else if(on_stack[u]) {
                if(preorder[u] < lowlink[v]) {
                    lowlink[v] = preorder[u];
                }
            }
        }

        if(preorder[v] == lowlink[v]) {
            while(true) {
                int component_vertex = component_vertices.top();
                component_vertices.pop();
                on_stack[component_vertex] = false;
                components[component_vertex] = component_no;

                if(component_vertex == v) {
                    break;
                }
            }
            component_no++;
        }
    }

    std::vector<int> Graph::scc_kosaraju() {
        // Postorder obilazak originalnog grafa (top_sort_dfs pre obrtanja)
        std::vector<bool> visited(this->m_n, false);
        std::vector<int> postorder;

        for(int i = 0; i < this->m_n; i++) {
            if(!visited[i]) {
                top_sort_dfs(i, visited, postorder);
            }
        }

        std::vector<std::vector<int>> transposed = transposed_neighbours();
        std::vector<int> components(this->m_n, -1);
        int component_no = 0;

        // Cvorove obradjujemo u opadajucem postorder redosledu, DFS na transponovanom grafu
        for(int i = this->m_n - 1; i >= 0; i--) {
            int v = postorder[i];
            if(components[v] == -1) {
                scc_kosaraju_dfs(v, components, component_no++, transposed);
            }
        }

        return components;
    }

    std::vector<std::vector<int>> Graph::transposed_neighbours() {
        std::vector<std::vector<int>> transposed(this->m_n);

        for(int i = 0; i < this->m_n; i++) {
            for(int u : this->m_neighbours[i]) {
                transposed[u].push_back(i);
            }
        }

        return transposed;
    }

    void Graph::scc_kosaraju_dfs(int v, std::vector<int>& components, int component_no, const std::vector<std::vector<int>>& transposed_neighbours) {
        components[v] = component_no;

        for(int u : transposed_neighbours[v]) {
            if(components[u] == -1) {
                scc_kosaraju_dfs(u, components, component_no, transposed_neighbours);
            }
        }
    }

    std::vector<int> Graph::euler_cycle(int start_vertex) {
        std::vector<int> in_degrees(this->m_n, 0);
        std::vector<int> out_degrees(this->m_n, 0);

        for(int v = 0; v < this->m_n; v++) {
            for(int u : this->m_neighbours[v]) {
                out_degrees[v]++;
                in_degrees[u]++;
            }
        }

        for(int v = 0; v < this->m_n; v++) {
            if(in_degrees[v] != out_degrees[v]) {
                return {};
            }
        }

        if(out_degrees[start_vertex] == 0) {
            return {};
        }

        return hierholzer(start_vertex);
    }

    std::vector<int> Graph::euler_path() {
        std::vector<int> in_degrees(this->m_n, 0);
        std::vector<int> out_degrees(this->m_n, 0);

        for(int v = 0; v < this->m_n; v++) {
            for(int u : this->m_neighbours[v]) {
                out_degrees[v]++;
                in_degrees[u]++;
            }
        }

        int start_vertex = -1;
        int end_vertex = -1;

        for(int v = 0; v < this->m_n; v++) {
            if(out_degrees[v] == in_degrees[v] + 1) {
                if(start_vertex != -1) {
                    return {};
                }
                start_vertex = v;
            } else if(in_degrees[v] == out_degrees[v] + 1) {
                if(end_vertex != -1) {
                    return {};
                }
                end_vertex = v;
            } else if(in_degrees[v] != out_degrees[v]) {
                return {};
            }
        }

        if(start_vertex == -1) {
            return {};
        }

        return hierholzer(start_vertex);
    }

    std::vector<int> Graph::hierholzer(int start) {
        if(!m_directed) {
            throw std::invalid_argument("hierholzer: only directed graphs are supported");
        }

        // Grane se brisu tokom obilaska, pa se radi nad kopijom liste povezanosti
        std::vector<std::vector<int>> neighbours = this->m_neighbours;

        std::vector<int> path;
        std::stack<int> current_path;

        current_path.push(start);

        while(!current_path.empty()) {
            int current_vertex = current_path.top();

            if(neighbours[current_vertex].size() > 0) {
                int next_vertex = neighbours[current_vertex].back();
                neighbours[current_vertex].pop_back();
                current_path.push(next_vertex);
            } else {
                path.push_back(current_vertex);
                current_path.pop();
            }
        }

        std::reverse(path.begin(), path.end());

        // Ako je neka grana ostala neposecena, graf nije povezan
        for(int v = 0; v < this->m_n; v++) {
            if(!neighbours[v].empty()) {
                return {};
            }
        }

        return path;
    }
}
