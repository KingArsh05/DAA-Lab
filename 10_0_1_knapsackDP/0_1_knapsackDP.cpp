#include <iostream>
#include <vector>
using namespace std;

int main() {
  int n, capacity;

  cout << "\n\nEnter number of objects = ";
  cin >> n;

  cout << "Enter size of knapsack = ";
  cin >> capacity;

  vector<int> weight(n), profit(n);

  cout << "\nEnter weight and profit for each object = \n";
  for (int i = 0; i < n; i++) {
    cout << "Object: " << i + 1 << endl;
    cout << "Weight = ";
    cin >> weight[i];
    cout << "Profit = ";
    cin >> profit[i];
    cout << endl;
  }

  vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));

  for (int i = 1; i <= n; i++) {
    for (int w = 1; w <= capacity; w++) {
      if (weight[i - 1] <= w)
        dp[i][w] = max(profit[i - 1] + dp[i - 1][w - weight[i - 1]], dp[i - 1][w]);
      else
        dp[i][w] = dp[i - 1][w];
    }
  }

  cout << "\nSolution using Dynamic Programming ->\n";
  cout << "Maximum Profit = " << dp[n][capacity] << "\n";

  // To find items included
  int w = capacity;
  cout << "Objects included (index 1-based): ";
  for (int i = n; i > 0 && w > 0; i--) {
    if (dp[i][w] != dp[i - 1][w]) {
      cout << i << " ";
      w -= weight[i - 1];
    }
  }
  cout << "\n\n";

  return 0;
}
