#include <iostream>
#include <vector>
#include <iomanip>
#include <climits>
using namespace std;

void floydWarshall() {
  int n;
  cout << "\nEnter number of cities: ";
  cin >> n;

  vector<vector<int>> dist(n, vector<int>(n));

  cout << "\nEnter distance matrix (use 9999 for no direct path):\n";
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cin >> dist[i][j];
    }
  }

  // Floyd-Warshall Algorithm
  for (int k = 0; k < n; k++) {
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        if (dist[i][k] != 9999 && dist[k][j] != 9999 &&
            dist[i][j] > dist[i][k] + dist[k][j]) {
          dist[i][j] = dist[i][k] + dist[k][j];
        }
      }
    }
  }

  cout << "\nMinimum distance between every pair of cities:\n";
  cout << setw(3) << " ";
  for (int i = 0; i < n; i++)
    cout << setw(3) << "C" << i + 1;
  cout << "\n";

  for (int i = 0; i < n; i++) {
    cout << "C" << i + 1 << " ";
    for (int j = 0; j < n; j++) {
      if (dist[i][j] == 9999)
        cout << setw(3) << "INF";
      else
        cout << setw(4) << dist[i][j];
    }
    cout << "\n";
  }
}

int main() {
  cout << "\n\n=== Floyd-Warshall Algorithm ===\n";
  floydWarshall();
  cout<<"\n\n";
  return 0;
}
