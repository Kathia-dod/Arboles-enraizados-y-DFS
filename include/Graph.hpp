#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>

class RootedTree{
  private:
    int n;                                // NUMERO DE VERTICES
    std::vector<std::vector<int>> adj;    // ADJUNTA
    std::vector<long long> values;        // VALOR ASOCIADO A CADA NODO

  public:
    explicit RootedTree(int v);

    void addEdge(int u, int v);
    void setValue(int u, long long value);

    int size() const;
    long long getValue(int u) const;

    const std::vector<int>& neigbors(int u) const;
    
};

#endif
