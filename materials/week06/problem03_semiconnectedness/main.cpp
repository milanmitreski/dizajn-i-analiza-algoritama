#include <iostream>
#include "../graph.hpp"

int main() {
    int n, m;
    std::cin >> n >> m;
    
    matf_daa::Graph g(n, true);
    
    int u, v;
    while(m--) {
        std::cin >> u >> v;
        g.add_edge(u, v);
    }

    std::cout << (g.semiconnected() ? "DA" : "NE") << std::endl;

    return 0;
}
