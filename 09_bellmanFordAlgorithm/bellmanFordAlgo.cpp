#include <iostream>
#include <vector>
#include <limits>
using namespace std;

struct Edge {
  int u, v, w;
};

int main() {
  int n, e;
  cout << "\n\nEnter number of places: ";
  cin >> n;
  cout << "Enter number of edges (direct paths): ";
  cin >> e;

  vector<Edge> edges(e);
  cout << "Enter each edge as: start_place end_place weight\n";
  for (int i = 0; i < e; i++) {
    cin >> edges[i].u >> edges[i].v >> edges[i].w;
    edges[i].u--; edges[i].v--; // convert to 0-based index
  }

  int start, end;
  cout << "Enter starting place index (home) (1-" << n << "): ";
  cin >> start;
  cout << "Enter destination place index (college) (1-" << n << "): ";
  cin >> end;
  start--; end--;

  vector<int> dist(n, INT_MAX);
  vector<int> parent(n, -1);
  dist[start] = 0;

  for (int i = 0; i < n - 1; i++) {
    for (auto &edge : edges) {
      if (dist[edge.u] != INT_MAX && dist[edge.u] + edge.w < dist[edge.v]) {
        dist[edge.v] = dist[edge.u] + edge.w;
        parent[edge.v] = edge.u;
      }
    }
  }

  // Check for negative weight cycles
  for (auto &edge : edges) {
    if (dist[edge.u] != INT_MAX && dist[edge.u] + edge.w < dist[edge.v]) {
      cout << "Graph contains a negative weight cycle!\n";
      return 0;
    }
  }

  vector<int> path;
  for (int v = end; v != -1; v = parent[v]) {
    path.insert(path.begin(), v);
  }

  cout << "\nShortest path from home to college: ";
  for (int i = 0; i < path.size(); i++) {
    cout << path[i] + 1;
    if (i != path.size() - 1) cout << " -> ";
  }
  cout << "\nMinimum distance = " << dist[end] << "\n\n";

  return 0;
}
