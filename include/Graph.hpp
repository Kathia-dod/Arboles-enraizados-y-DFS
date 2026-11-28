#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>

class RootedTree{
  private:
    int n;                                //NUMERO DE VERTICES
    std::vector<std::vector<int>> adj;    //ADJUNTA

  public:
    explicit RootedTree(int v);

    void addEdge(int u, int v);
    
};

#endif
