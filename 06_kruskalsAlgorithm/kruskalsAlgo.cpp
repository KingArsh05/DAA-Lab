#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
  int u, v, cost;
};

bool compare(Edge a, Edge b) {
  return a.cost < b.cost;
}

int findParent(int node, vector<int>& parent) {
  if (parent[node] == node)
    return node;
  return parent[node] = findParent(parent[node], parent);
}

void unionSet(int u, int v, vector<int>& parent, vector<int>& rank) {
  int pu = findParent(u, parent);
  int pv = findParent(v, parent);

  if (rank[pu] < rank[pv])
    parent[pu] = pv;
  else if (rank[pu] > rank[pv])
    parent[pv] = pu;
  else {
    parent[pv] = pu;
    rank[pu]++;
  }
}

void kruskalMST(vector<Edge>& edges, int n) {
  sort(edges.begin(), edges.end(), compare);

  vector<int> parent(n);
  vector<int> rank(n, 0);

  for (int i = 0; i < n; i++)
    parent[i] = i;

  vector<Edge> result;
  int totalCost = 0;

  for (auto edge : edges) {
    int pu = findParent(edge.u, parent);
    int pv = findParent(edge.v, parent);

    if (pu != pv) {
      result.push_back(edge);
      totalCost += edge.cost;
      unionSet(pu, pv, parent, rank);
    }
  }

  cout << "\nConnections included in the Minimum Spanning Tree:\n";
  cout << "College1\tCollege2\tCost\n";
  for (auto edge : result) {
    cout << edge.u + 1 << "\t\t" << edge.v + 1 << "\t\t" << edge.cost << endl;
  }

  cout << "\nMinimum Total Cost to Connect All Colleges = " << totalCost << endl;
}

int main() {
  int n, e;
  cout << "\n\nEnter number of colleges: ";
  cin >> n;

  cout << "Enter number of possible connections: ";
  cin >> e;

  vector<Edge> edges(e);
  cout << "\nEnter connection details (College1 College2 Cost):\n";
  for (int i = 0; i < e; i++) {
    cin >> edges[i].u >> edges[i].v >> edges[i].cost;
    edges[i].u--;
    edges[i].v--;
  }

  kruskalMST(edges, n);
  cout<<"\n\n";
  return 0;
}
