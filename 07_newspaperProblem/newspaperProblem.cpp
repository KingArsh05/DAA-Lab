#include<iostream>
#include<vector>
#include<limits>
using namespace std;

int findMinDistanceCity(vector<bool>& visited, vector<vector<int>>& cost, int currentCity) {
  int n = cost.size();
  int minCost = INT_MAX, nextCity = -1;
  for (int i = 0; i < n; i++) {
    if (!visited[i] && cost[currentCity][i] < minCost && cost[currentCity][i] != 0) {
      minCost = cost[currentCity][i];
      nextCity = i;
    }
  }
  return nextCity;
}

int main() {
  int n;
  cout << "\n\nEnter number of localities: ";
  cin >> n;

  vector<vector<int>> cost(n, vector<int>(n));
  cout << "Enter cost matrix:\n";
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cin >> cost[i][j];
    }
  }

  int start;
  cout << "Enter starting locality (1-" << n << "): ";
  cin >> start;
  start--;

  vector<bool> visited(n, false);
  int totalCost = 0;
  int currentCity = start;
  visited[currentCity] = true;

  cout << "\nRoute: " << currentCity + 1;

  for (int i = 1; i < n; i++) {
    int nextCity = findMinDistanceCity(visited, cost, currentCity);
    if (nextCity == -1) break;
    visited[nextCity] = true;
    totalCost += cost[currentCity][nextCity];
    currentCity = nextCity;
    cout << " -> " << currentCity + 1;
  }

  totalCost += cost[currentCity][start];
  cout << " -> " << start + 1;
  cout << "\n\nMinimum total distance = " << totalCost << "\n\n";
  return 0;
}
