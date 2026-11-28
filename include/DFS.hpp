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
    std::vector<int> visitOrder;

    void dfsRecur(int u, int p, int d);
  
  public:
    DFS(const Graph& g, int r = 1);
    
    void dfs();
    void dfsIterativo();

    int getParent(int u) const;
    int getDepth(int u) const;
    int getSubtreeSize(int u) const;
    int getTIn(int u) const;
    int getTOut(int u) const;
    std::vector<int> getVisitOrder() const;
};

#endif
