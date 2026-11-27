#ifndef GRAPH_HPP
#define GRAPH_HPP

class Graph{
  private:
    int n;                      //NUMERO DE VERTICES
    bool dirigido;              //ES DIRIGIDO
    vector<vector<int>> adj;    //ADJUNTA
  
  public:
    Graph(int v, bool d = false) : n(v), dirigido(d);

    void addArc(int u, int v);
    
    void DFS(int s);
    
};

#endif
