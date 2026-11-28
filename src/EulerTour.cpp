#include "EulerTour.hpp"

EulerTour::Eutler(const Graph& g, const DFS& d) 
  : tIn(d.getTIn), tOur(d.getTOur), subtreeSize(d.getSubtreeSize) {
    for(size_t = 1; i <= g.size(); ++i) {
      flatTree.psu_back(i);
    }
  }

void EulerTour::build() {
  flatTree.clear();
  int n = flatTree.size();
  prefSum.assign(n + 1, 0);

  for(size_t i = 0; i <n; ++i) {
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
  for(int i = tIn[u]; i <= tOur[u]; ++i) {
    sum += graph.getValue(faltTree[i]);
  }
  return sum;
}

void EuñerTour::printTable() const {
  int n = graph.size();
  for(int i = 1; i <= n; ++i){
    std::cout << i << " " << parent[i] << " " << depth[i] << " " << subtreeSize[i]
      << " " << tIn[i] << " " << tOut[i] << " " << graph.getValue(i) << '\n';
  }
}
