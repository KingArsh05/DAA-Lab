#include<iostream>
#include<vector>
#include<limits>
using namespace std;

int findMinDistance(vector<int>& dist, vector<bool>& visited) {
  int minDist = INT_MAX, minIndex = -1;
  for (int i = 0; i < dist.size(); i++) {
    if (!visited[i] && dist[i] <= minDist) {
      minDist = dist[i];
      minIndex = i;
    }
  }
  return minIndex;
}

int main() {
  int n;
  cout << "\n\nEnter number of places (including home and college): ";
  cin >> n;

  vector<vector<int>> cost(n, vector<int>(n));
  cout << "Enter adjacency matrix (0 if no direct path):\n";
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cin >> cost[i][j];
    }
  }

  int start, end;
  cout << "Enter starting place (home) index (1-" << n << "): ";
  cin >> start;
  cout << "Enter destination place (college) index (1-" << n << "): ";
  cin >> end;
  start--; end--;

  vector<int> dist(n, INT_MAX);
  vector<int> parent(n, -1);
  vector<bool> visited(n, false);
  dist[start] = 0;

  for (int count = 0; count < n-1; count++) {
    int u = findMinDistance(dist, visited);
    if (u == -1) break;
    visited[u] = true;

    for (int v = 0; v < n; v++) {
      if (!visited[v] && cost[u][v] != 0 && dist[u] != INT_MAX 
          && dist[u] + cost[u][v] < dist[v]) {
        dist[v] = dist[u] + cost[u][v];
        parent[v] = u;
      }
    }
  }

  vector<int> path;
  for (int v = end; v != -1; v = parent[v]) {
    path.insert(path.begin(), v);
  }

  cout << "\nShortest path from home to college: ";
  for (int i = 0; i < path.size(); i++) {
    cout << path[i] + 1;
    if (i != path.size()-1) cout << " -> ";
  }

  cout << "\nMinimum distance = " << dist[end] << "\n\n";
  return 0;
}
