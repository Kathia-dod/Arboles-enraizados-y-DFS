#ifndef DFS_HPP
#define DFS_HPP

#include "Graph.hpp"
#include <vector>

class DFS{
  private:
    const Graph& graph;
    int root;
    int TIME;

    //Arreglos paralelos
    std::vector<int> parent;
    std::vector<int> depth;
    std::vector<int> subtreeSize;
    std::vector<int> tIn;
    std::vector<int> tOut;

    void dfsRecur(int u, int p, int d);
  
  public:
    DFS(const Grapth& g, int r = 0);

}

#endif
