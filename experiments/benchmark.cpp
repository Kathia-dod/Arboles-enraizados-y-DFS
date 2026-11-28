#include "Graph.hpp"
#include "DFS.hpp"
#include "EulerTour.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <iomanip>

Graph buildRandomTree(int n) {
    Graph g(n);

    for (int i = 2; i <= n; i++) {
        int parent = rand() % (i - 1) + 1;
        g.addEdge(parent, i);
    }

    for (int i = 1; i <= n; i++) 
        g.setValue(i, 1); 

    return g;
}

Graph buildChainTree(int n) {
    Graph g(n);

    for (int i = 1; i < n; i++) 
        g.addEdge(i, i + 1);

    for (int i = 1; i <= n; i++) 
        g.setValue(i, 1);

    return g;
}


int main() {
    srand(12345);
    int n = 10;

    Graph g = buildRandomTree(n);
    Graph chainTree = buildChainTree(n);
    
    DFS dfsRec(g, 1);
    auto start = std::chrono::high_resolution_clock::now();
    dfsRec.dfs();
    auto end = std::chrono::high_resolution_clock::now();
    double recursiveTime =
        std::chrono::duration<double, std::milli>(end - start).count();
    
    DFS dfsIt(g, 1);
    start = std::chrono::high_resolution_clock::now();
    dfsIt.dfsIterativo();
    end = std::chrono::high_resolution_clock::now();
    double iterativeTime =
        std::chrono::duration<double, std::milli>(end - start).count();
        
    std::cout << "Arboles creados\n";
    std::cout << "DFS recursivo: " << recursiveTime << " ms\n";
    std::cout << "DFS iterativo: " << iterativeTime << " ms\n";
    return 0;
}



