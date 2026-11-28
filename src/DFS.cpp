#include "DFS.hpp"
#include <stack>
#include <algorithm>
#include <cassert>

DFS::DFS(const Graph& g, int r) : graph(g), root(r), TIME(0),
                                  parent(g.size() + 1, -1),
                                  depth(g.size() + 1, 0),
                                  subtreeSize(g.size() + 1, 0),
                                  tIn(g.size() + 1, -1),
                                  tOut(g.size() + 1, -1) {}

                                  
void DFS::dfsRecur(int u, int p, int d) {
  parent[u] = p;
  depth[u] = d;
  subtreeSize[u] = 1;
  tIn[u] = TIME++;
  visitOrder.push_back(u);

  for(const int &v : graph.neighbors(u)) {
    if(v == p) continue;
    dfsRecur(v, u, d + 1);
    subtreeSize[u] += subtreeSize[v];
  }

  tOur[u] = TIME - 1;
}

void DFS::dfs() {
  for(int i = 0; i <= graph.size(); ++i){
    parent[i] = -1;
    tIn[i] = -1;
    tOut[i] = -1;
  }
  TIME = 0;
  visitOrder.clear();
  dfsRecur(root, -1, 0);
}

int DFS::getParent(int u) const { return parent[u]; }

int DFS::getDepth(int u) const { return depth[u]; }

int DFS::getSubtreeSize(int u) const { return subtreeSize[u]; }

int DFS::getTIn(int u) const { return tIn[u]; }

int DFS::getTOut(int u) const { return tOut[u]; }

std::vector<int> DFS::getVisitOrder() const { return visitOrder; }

void DFS::dfsIterativo() {
  for(size_t i = 0; i <= graph.size(); ++i){
    parent[i] = -1;
    depth[i] = 0;
    subtreeSize[i] = 1;
    tIn[i] = -1;
    tOut[i] = -1;
  }
  TIME = 0;
  visitOrder.clear();
  
  struct Data {
    int u, p; 
    size_t idx;
  };

  std::stack<Data> s;

  parent[root] = -1;
  depth[root] = 0;
  tIn[root] = TIME++;
  visitOrder.push_back(root);
  s.push({root, -1, 0});

  while(!s.empty()) {
    Data f = s.top();
    s.pop();

    int u = f.u,
        p = f.p;
    size_t idx = f.idx;

    const auto& vecinos = graph.neighbors(u);

    if(idx < vecinos.size()){
      s.push({u,p, idx + 1});
      int v = vecinos[idx];
      if (v == p) continue;

      parent[v] = u;
      depth[v] = depth[u] + 1;
      tIn[v] = TIME++;
      visitOrder.push_back(v);
      s.push({v, u, 0});
    }
    else {
      tOut[u] = TIME - 1;
      if(p != -1) 
        subtreeSize[p] += subtreeSize[u];
    }
  }

}

