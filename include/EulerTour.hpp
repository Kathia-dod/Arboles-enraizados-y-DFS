#ifndef EULER_TOUR_HPP
#define EULER_TOUR_HPP

#include "Graph.hpp"
#include "DFS.hpp"
#include <vector>

class EulerTour{
  private:
    const Graph& graph;
    std::vector<int> flatTree;
    std::vector<long long> prefSum;
    std::vector<int> tIn;
    std::vector<int> tOut;
    std::vector<int> subtreeSize;
  
  public:
    EulerTour(const Graph& g, const DFS& d);

    void build();

    long long querySubtree(int u) const;
    long long querySubtreeNaive(int u) const;

    void printTable(const DFS& d) const;
};

#endif
