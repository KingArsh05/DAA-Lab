#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int minKey(vector<int> &key, vector<bool> &mstSet, int n){
  int min = INT_MAX, min_index;
  for (int v = 0; v < n; v++){
    if (!mstSet[v] && key[v] < min){
      min = key[v];
      min_index = v;
    }
  }
  return min_index;
}

void printMST(vector<int> &parent, vector<vector<int>> &graph, int n){
  int totalCost = 0;
  cout << "\nEdges in Minimum Spanning Tree (MST):\n";
  cout << "City1\tCity2\tCost\n";
  for (int i = 1; i < n; i++){
    cout << parent[i] + 1 << "\t" << i + 1 << "\t" << graph[i][parent[i]] << endl;
    totalCost += graph[i][parent[i]];
  }
  cout << "\nMinimum Total Cost to Connect All Cities = " << totalCost << endl;
}

void primMST(vector<vector<int>> &graph, int n){
  vector<int> parent(n);
  vector<int> key(n, INT_MAX);
  vector<bool> mstSet(n, false);

  key[0] = 0;
  parent[0] = -1;

  for (int count = 0; count < n - 1; count++){
    int u = minKey(key, mstSet, n);
    mstSet[u] = true;

    for (int v = 0; v < n; v++){
      if (graph[u][v] && !mstSet[v] && graph[u][v] < key[v]){
        parent[v] = u;
        key[v] = graph[u][v];
      }
    }
  }

  printMST(parent, graph, n);
}

int main(){
  int n, e;
  cout << "\n\nEnter number of cities: ";
  cin >> n;

  cout << "Enter number of connections: ";
  cin >> e;

  vector<vector<int>> graph(n, vector<int>(n, 0));

  cout << "\nEnter connection details (City1 City2 Cost):\n";
  for (int i = 0; i < e; i++){
    int u, v, cost;
    cin >> u >> v >> cost;
    u--;
    v--;
    graph[u][v] = cost;
    graph[v][u] = cost;
  }

  primMST(graph, n);

  cout<<"\n\n";
  return 0;
}
