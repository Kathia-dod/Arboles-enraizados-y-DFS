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

}


