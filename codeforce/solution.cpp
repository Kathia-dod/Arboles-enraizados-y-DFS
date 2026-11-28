#include <bits/stdc++.h>

using namespace std;

vector<vector<int>> adj;
vector<int> tIn;
vector<int> subtreeSize;
vector<int> visitOrder;

int TIME = 0;

void dfs(int u) {
  tIn[u] = TIME++;
  subtreeSize[u] = 1;
  visitOrder.push_back(u);

  for(int v : adj[u]) {
    dfs(v);
    subtreeSize[u] += subtreeSize[v];
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;

  adj.resize(n + 1);
  tIn.assign(n + 1, - 1);
  subtreeSize.assign(n + 1, 0);

  for (int i = 2; i <= n; ++i) {
    int p;
    cin >> p;
    adj[p].push_back(i);
  }

  for(int i = 1; i <= n; ++i)
    sort(adj[i].begin(), adj[i].end());
  
  dfs(1);

  while(q--){  
    int u, k;
    cin >> u >> k;
    if (k > subtreeSize[u]) {
      cout << -1 << '\n';
    }
    else {
      int idx = tIn[u] + k - 1;
      cout << visitOrder[idx] << '\n';
    }
  }
  return 0;

}
