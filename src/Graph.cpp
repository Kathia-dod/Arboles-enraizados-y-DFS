#include "Graph.hpp"
#include <cassert>

Graph::Graph(int v) {
  assert(v > 0);
  n = v;
  adj.resize(v + 1);
  for(int i = 0; i <= v; ++i) 
    values.push_back(0);
}

void Graph::addEdge(int u, int v) {
  assert(u >= 1 && u <= n && v >= 1 && v <= n);
  adj[u].push_back(v);
  adj[v].push_back(u);
}

void Graph::setValue(int u, long long x) {
  assert(u >= 1 && u <= n);
  values[u] = x;
}

int Graph::size() const {
  return n;
}

long long Graph::getValue(int u) const {
  assert(u >= 1 && u <= n);
  return values[u];
} 

std::vector<int> Graph::neighbors(int u) const {
  assert(u >= 1 && u <= n);
  return adj[u];
}

