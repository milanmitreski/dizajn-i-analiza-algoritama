#include <iostream>
#include <vector>
#include "../graph.hpp"

int main() {
    int n, m;
    std::cin >> n >> m;

    matf_daa::Graph g(n, false);

    int u, v;
    for (int i = 0; i < m; i++) {
        std::cin >> u >> v;
        g.add_edge(u, v);
    }

    std::vector<int> components = g.components_after_removal();

    for (int i = 0; i < n; i++) {
        std::cout << components[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}
