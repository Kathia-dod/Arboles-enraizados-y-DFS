#include "Graph.hpp"
#include "DFS.hpp"
#include "EulerTour.hpp"
#include <iostream>
#include <fstream>
#include <string>

int main() {
    std::string rutaArchivo = "examples/tree1.txt";
    std::cout << "Ingrese la ruta del archivo (Enter para usar '" << rutaArchivo << "'): ";

    std::string entrada;
    std::getline(std::cin, entrada);
    if (!entrada.empty()) {
        rutaArchivo = entrada;
    }

    std::ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo '" << rutaArchivo << "'.\n";
        return 1;
    }

    int n;
    if (!(archivo >> n) || n <= 0) {
        std::cerr << "Error: Cantidad de nodos invalida en el archivo.\n";
        return 1;
    }

    // 1. Construir el grafo y asignar valores a cada nodo (1-indexado)
    Graph g(n);
    for (int i = 1; i <= n; ++i) {
        long long val;
        archivo >> val;
        g.setValue(i, val);
    }

    // 2. Leer las n - 1 aristas del arbol
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        archivo >> u >> v;
        g.addEdge(u, v);
    }

    // 3. Ejecutar DFS enraizado en el nodo 1
    int root = 1;
    DFS dfs(g, root);
    dfs.dfs(); // Tambien puedes alternar con dfs.dfsIterativo();

    // 4. Construir el recorrido de Euler y arreglo de sumas de prefijos
    EulerTour euler(g, dfs);
    euler.build();

    std::cout << "\n=== Tabla del Arbol Enraizado y Euler Tour (" << rutaArchivo << ") ===\n";
    euler.printTable(dfs);

    // 5. Procesar consultas de suma de subarboles
    int q;
    if (archivo >> q) {
        std::cout << "\n=== Consultas de Suma de Subarboles ===\n";
        for (int i = 0; i < q; ++i) {
            int u;
            archivo >> u;

            long long sumaRapida = euler.querySubtree(u);
            long long sumaIngenua = euler.querySubtreeNaive(u);

            std::cout << "Consulta #" << (i + 1) << " (Subarbol nodo " << u << "): "
                      << "O(1) = " << sumaRapida
                      << " | O(N) = " << sumaIngenua;

            if (sumaRapida == sumaIngenua) {
                std::cout << " [OK]\n";
            } else {
                std::cout << " [ERROR: Discrepancia]\n";
            }
        }
    }

    archivo.close();
    return 0;
}
