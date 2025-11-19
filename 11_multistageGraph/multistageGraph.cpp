#include <iostream>
#include <vector>
#include <climits>
using namespace std;

struct Edge {
  int u, v, cost;
};

void forward() {
  int n, e, stages;
  cout << "\nFORWARD APPROACH:\n";
  cout << "Enter number of vertices: ";
  cin >> n;
  cout << "Enter number of edges: ";
  cin >> e;
  cout << "Enter number of stages: ";
  cin >> stages;

  vector<Edge> edges(e);
  cout << "\nEnter edges (source destination cost):\n";
  for (int i = 0; i < e; i++)
    cin >> edges[i].u >> edges[i].v >> edges[i].cost;

  vector<int> stage(n + 1);
  cout << "\nEnter stage number for each vertex (1 to " << stages << "):\n";
  for (int i = 1; i <= n; i++) {
    cout << "Vertex " << i << ": ";
    cin >> stage[i];
  }

  vector<int> cost(n + 1, INT_MAX);
  vector<int> nextVertex(n + 1, -1);

  cost[1] = 0; // source node (stage 1)

  for (int s = 1; s <= stages; s++) {
    for (auto &edge : edges) {
      if (stage[edge.u] == s) {
        if (cost[edge.v] > cost[edge.u] + edge.cost) {
          cost[edge.v] = cost[edge.u] + edge.cost;
          nextVertex[edge.u] = edge.v;
        }
      }
    }
  }

  cout << "\nMinimum cost from source to each vertex:\n";
  for (int i = 1; i <= n; i++)
    cout << "Vertex " << i << " -> Cost: " << (cost[i] == INT_MAX ? -1 : cost[i]) << endl;

  cout << "\nShortest path from source (1) to destination (" << n << "): ";
  int cur = 1;
  cout << cur;
  while (nextVertex[cur] != -1) {
    cout << " -> " << nextVertex[cur];
    cur = nextVertex[cur];
  }
  cout << "\nTotal Minimum Cost = " << cost[n] << "\n";
}

void backward() {
  int n, e, stages;
  cout << "\nBACKWARD APPROACH:\n";
  cout << "Enter number of vertices: ";
  cin >> n;
  cout << "Enter number of edges: ";
  cin >> e;
  cout << "Enter number of stages: ";
  cin >> stages;

  vector<Edge> edges(e);
  cout << "\nEnter edges (source destination cost):\n";
  for (int i = 0; i < e; i++)
    cin >> edges[i].u >> edges[i].v >> edges[i].cost;

  vector<int> stage(n + 1);
  cout << "\nEnter stage number for each vertex (1 to " << stages << "):\n";
  for (int i = 1; i <= n; i++) {
    cout << "Vertex " << i << ": ";
    cin >> stage[i];
  }

  vector<int> cost(n + 1, INT_MAX);
  vector<int> nextVertex(n + 1, -1);

  cost[n] = 0; // destination node (last stage)

  for (int s = stages; s >= 1; s--) {
    for (auto &edge : edges) {
      if (stage[edge.u] == s) {
        if (cost[edge.u] > edge.cost + cost[edge.v]) {
          cost[edge.u] = edge.cost + cost[edge.v];
          nextVertex[edge.u] = edge.v;
        }
      }
    }
  }

  cout << "\nMinimum cost from each vertex to destination:\n";
  for (int i = 1; i <= n; i++)
    cout << "Vertex " << i << " -> Cost: " << (cost[i] == INT_MAX ? -1 : cost[i]) << endl;

  cout << "\nShortest path from source (1) to destination (" << n << "): ";
  int cur = 1;
  cout << cur;
  while (nextVertex[cur] != -1) {
    cout << " -> " << nextVertex[cur];
    cur = nextVertex[cur];
  }
  cout << "\nTotal Minimum Cost = " << cost[1] << "\n";
}

int main() {
  int choice;
  cout << "\n\nChoose method:\n1. Forward\n2. Backward\nEnter choice: ";
  cin >> choice;

  if (choice == 1)
    forward();
  else
    backward();
  cout<<"\n\n";
  return 0;
}
