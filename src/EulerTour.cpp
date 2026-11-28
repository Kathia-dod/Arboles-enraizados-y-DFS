#include "EulerTour.hpp"
#include <iostream>

EulerTour::EulerTour(const Graph& g, const DFS& d) : graph(g) {
  int n = g.size();
  tIn.resize(n + 1);
  tOut.resize(n + 1);

  for(int i = 1; i <= n; ++i){
    tIn[i] = d.getTIn(i);
    tOut[i] = d.getTOut(i);
  }
  flatTree = d.getVisitOrder();
}

void EulerTour::build() {
  int n = flatTree.size();
  prefSum.assign(n + 1, 0);

  for(int i = 0; i <n; ++i) {
    int x = flatTree[i];
    prefSum[i + 1] = prefSum[i] + graph.getValue(x);
  }
}

long long EulerTour::querySubtree(int u) const {
  int l = tIn[u];
  int r = tOur[u];
  return prefSum[r + 1] - prefSum[l];
}

long long EulerTour::querySubtreeNaive(int u) const {
  long long sum = 0;
  for(int i = tIn[u]; i <= tOut[u]; ++i) {
    sum += graph.getValue(flatTree[i]);
  }
  return sum;
}

void EulerTour::printTable(const DFS& d) const {
  int n = graph.size();
  std::cout << "Node | Padre | Prof | TamSub | tIn | tOut | Value\n";
  std::cout << "-------------------------------------------------\n";
  for(int i = 1; i <= n; ++i){
    std::cout << i << " | " 
              << d.getParent(i) << " | " 
              << d.getDepth(i) << " | " 
              << d.setSubtreeSize(i) << " | " 
              << tIn[i] << " | " 
              << tOut[i] << " | " 
              << graph.getValue(i) << '\n';
  }
  for (size_t i = 0; i < flatTree.size(); ++i)
    std::cout << flatTree[i] << " ";
  std::cout << "\n";
}
