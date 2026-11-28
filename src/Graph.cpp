#include "Graph.hpp"

Graph::Graph(int v) : n(v);

void Graph::addEdge(int u, int v) {
  adj[u].push_back(v);
  adj[v].push_back(u);
}

void Graph::setValue(int u, long long x) {
  value[u] = x;
}

int Graph::size() const {
  return n;
}

long long Graph::getValue(int u) const {
 return value[u];
} 

std::vector<int> Graph::neighbors(int u) const {
  return adj[u];
}

