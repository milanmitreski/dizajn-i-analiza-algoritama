#include <iostream>
#include <vector>
#include <algorithm>
#include "../segtree.hpp"

struct Node { 
    int sum, best_prefix, best_suffix, best_sum;
};

Node combine(Node a, Node b) {
    Node result;
    result.sum = a.sum + b.sum;
    result.best_prefix = std::max(a.best_prefix, a.sum + b.best_prefix);
    result.best_suffix = std::max(b.best_suffix, b.sum + a.best_suffix);
    result.best_sum = std::max({a.best_sum, b.best_sum, a.best_suffix + b.best_prefix});
    return result;
}

Node leaf(int x) {
    return {x, x, x, x};
}

int main() {
    int n;
    std::cin >> n;

    std::vector<Node> arr(n);
    int x;
    for (int i = 0; i < n; i++) {
        std::cin >> x;
        arr[i] = leaf(x);
    }

    Node neutral = {0, INT_MIN, INT_MIN, INT_MIN};
    matf_daa::SegmentTree<Node> segtree(arr, neutral, combine);

    int q;
    std::cin >> q;
    int type;
    int a, b;
    while (q--) {
        std::cin >> type >> a >> b;
        if (type == 1) {
            segtree.point_update(a, leaf(b));
        } else {
            std::cout << segtree.range_query(a, b).best_sum << "\n";
        }
    }

    return 0;
}
