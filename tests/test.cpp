#include "Graph.hpp"
#include "DFS.hpp"
#include "EulerTour.hpp"
#include <iostream>
#include <cassert>

void test_laaksonen_tree() {
    Graph tree(9);
    tree.add_edge(1, 2); tree.add_edge(1, 3); tree.add_edge(1, 4); tree.add_edge(1, 5);
    tree.add_edge(2, 6);
    tree.add_edge(4, 7); tree.add_edge(4, 8); tree.add_edge(4, 9);

    int vals[] = {0, 2, 3, 5, 3, 1, 4, 4, 3, 1};
    for (int i = 1; i <= 9; ++i) tree.set_value(i, vals[i]);

    DFS dfs_rec(tree, 1);
    dfs_rec.dfs();

    DFS dfs_it(tree, 1);
    dfs_it.dfsIterativo();

    assert(dfs_rec.getParent(1) == -1);
    assert(dfs_rec.getDepth(1) == 0);
    assert(dfs_rec.getDepth(8) == 2);
    assert(dfs_rec.getSubtreeSize(1) == 9);
    assert(dfs_rec.getSubtreeSize(4) == 4);
    assert(dfs_rec.getSubtreeSize(6) == 1);

    for (int i = 1; i <= 9; ++i) {
        assert(dfs_rec.getParent(i) == dfs_it.getParent(i));
        assert(dfs_rec.getDepth(i) == dfs_it.getDepth(i));
        assert(dfs_rec.getSubtreeSize(i) == dfs_it.getSubtreeSize(i));
        assert(dfs_rec.getTIn(i) == dfs_it.getTIn(i));
        assert(dfs_rec.getTOut(i) == dfs_it.getTOut(i));
    }

    EulerTour euler(tree, dfs_rec);
    euler.build();

    assert(euler.query_subtree_sum(4) == 11);
    for (int u = 1; u <= 9; ++u) {
        assert(euler.query_subtree_sum(u) == euler.query_subtree_naive(u));
    }

    std::cout << "[OK] test_laaksonen_tree\n";
}

void test_rerooting() {
    Graph tree(5);
    tree.add_edge(1, 2);
    tree.add_edge(2, 3);
    tree.add_edge(2, 4);
    tree.add_edge(4, 5);

    DFS dfs_r4(tree, 4);
    dfs_r4.dfs();

    assert(dfs_r4.getParent(4) == -1);
    assert(dfs_r4.getParent(2) == 4);
    assert(dfs_r4.getParent(1) == 2);
    assert(dfs_r4.getDepth(1) == 2);
    assert(dfs_r4.getSubtreeSize(4) == 5);
    assert(dfs_r4.getSubtreeSize(2) == 3);

    std::cout << "[OK] test_rerooting\n";
}

void test_edge_cases() {
    Graph single(1);
    single.set_value(1, 99);

    DFS dfs_single(single, 1);
    dfs_single.dfsIterativo();
    EulerTour euler_single(single, dfs_single);
    euler_single.build();

    assert(dfs_single.getParent(1) == -1);
    assert(dfs_single.getSubtreeSize(1) == 1);
    assert(euler_single.query_subtree_sum(1) == 99);

    const int N = 100000;
    Graph line_tree(N);
    for (int i = 1; i < N; ++i) {
        line_tree.add_edge(i, i + 1);
        line_tree.set_value(i, 1);
    }
    line_tree.set_value(N, 1);

    DFS dfs_line(line_tree, 1);
    dfs_line.dfsIterativo();
    EulerTour euler_line(line_tree, dfs_line);
    euler_line.build();

    assert(euler_line.query_subtree_sum(1) == N);
    assert(euler_line.query_subtree_sum(50001) == 50000);

    std::cout << "[OK] test_edge_cases\n";
}

int main() {
    test_laaksonen_tree();
    test_rerooting();
    test_edge_cases();
    std::cout << "\nTodas las pruebas unitarias pasaron exitosamente.\n";
    return 0;
} 
