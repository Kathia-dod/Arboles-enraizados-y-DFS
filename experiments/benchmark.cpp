#include "Graph.hpp"
#include "DFS.hpp"
#include "EulerTour.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <string>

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
    const int RECURSIVE_LIMIT = 10000;
    const int Q = 500;  
    std::vector<int> sizes = {1000, 10000, 100000, 1000000};
    
    for (int n : sizes) {
        std::cout << "\nCantidad de nodos: " << n << "\n";

        for (int type = 0; type < 2; type++) {
            Graph g = (type == 0) ? buildRandomTree(n) : buildChainTree(n);
            std::string treeType = (type == 0) ? "aleatorio" : "cadena";
            std::cout << "Tipo: " << treeType << "\n";
            
            DFS dfsRec(g, 1);
            DFS dfsIt(g, 1);
            
            double recursiveTime = -1;
            double iterativeTime = -1;
            
            if (treeType != "cadena" || n <= RECURSIVE_LIMIT) {
            	auto start = std::chrono::high_resolution_clock::now();
            	dfsRec.dfs();
            	auto end = std::chrono::high_resolution_clock::now();
            	recursiveTime = std::chrono::duration<double, std::milli>(end - start).count();
            }
            
            auto start = std::chrono::high_resolution_clock::now();
            dfsIt.dfsIterativo();
            auto end = std::chrono::high_resolution_clock::now();
            iterativeTime = std::chrono::duration<double, std::milli>(end - start).count();
            
            DFS &dfsUsed = (recursiveTime >= 0) ? dfsRec : dfsIt;
            EulerTour euler(g, dfsUsed);
            euler.build();
            
            std::vector<int> queries(Q);

            for (int i = 0; i < Q; i++) 
                queries[i] = rand() % n + 1;
                
            long long fastSum = 0;
            long long naiveSum = 0;

            start = std::chrono::high_resolution_clock::now();

            for (int i = 0; i < Q; i++) 
                fastSum += euler.querySubtree(queries[i]);            

            end = std::chrono::high_resolution_clock::now();

            double fastQueryTime = std::chrono::duration<double, std::milli>(end - start).count();

            start = std::chrono::high_resolution_clock::now();

            for (int i = 0; i < Q; i++) 
                naiveSum += euler.querySubtreeNaive(queries[i]);  

            end = std::chrono::high_resolution_clock::now();

            double naiveQueryTime = std::chrono::duration<double, std::milli>(end - start).count();
            
            std::cout << "DFS recursivo: " << recursiveTime << " ms\n";
            std::cout << "DFS iterativo: " << iterativeTime << " ms\n";
            std::cout << "Consultas Euler Tour: " << fastQueryTime << " ms\n";
            std::cout << "Consultas ingenuas: "<< naiveQueryTime << " ms\n"; 
            
            if (fastSum == naiveSum) {
                std::cout << "verificacion: correcta\n";
            } else {
                std::cout << "verificacion: resultados diferentes\n";
            }              
            
        }
    }
            
    return 0;
}



