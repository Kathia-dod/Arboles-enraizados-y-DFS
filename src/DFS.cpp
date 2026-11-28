#include "DFS.hpp"
#include <stack>
#include <algorithm>
#include <assert>

DFS::DFS(const Graph& g, int r) : graph(g), root(r), TIME(0),
                                  parent(g.size() + 1, -1),
                                  depth(g.size() + 1, 0),
                                  subtreeSize(g.size() + 1, 0),
                                  tIn(g.size() + 1, -1),
                                  tOut(g.size() + 1, -1) {}

                                  
void DFS::dfsRecur(int u, int p, int d) {
  parent[u] = p;
  depth[u] = d;
  subtree[u] = 1;
  tIn[u] = TIME++;
  visitOrder.push_back(u);

  for(const int &v : g.neighbors(u)) {
    if(v == p) continue;
    dfsRecur(v, u, d + 1);
    subtreeSize[u] += subtreeSize[v];
  }

  tour[u] = TIME - 1;
}

void DFS::dfs() {
  for(size_t = 0; i <= graph.size(); ++i){
    parent[i] = -1;
    tIn[i] = -1;
    tOut[i] = -1;
  }
  TIME = 0;
  visitOrder.clear();
  dfsRecur(root, -1, 0);
}

int DFS::getParent(int u) const { return parent[u]; }

int DFS::getDepht(int u) const { return depth[u]; }

int DFS::getSubtreeSize(int u) const { return subtreeSize[u]; }

int DFS::getTIn(int u) const { return tIn[u]; }

int DFS::getTOut(int u) const { return tOut[u]; }

