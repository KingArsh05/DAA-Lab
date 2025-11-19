#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Item {
  int weight;
  int profit;
  double ratio;
};

bool compare(Item a, Item b) {
  return a.ratio > b.ratio;
}

int main() {
  int n, capacity;

  cout << "\n\nEnter number of objects = ";
  cin >> n;

  cout << "Enter size of knapsack = ";
  cin >> capacity;

  vector<pair<int, int>> items;
  vector<Item> detailedItems;

  cout << "\nEnter profit and weight for each object = \n";
  for (int i = 0; i < n; i++) {
    int weight,profit;
    cout << "Object: "<<i+1<<endl;
    cout<<"Weight = ";
    cin>>weight;
    cout<<"Profit = ";
    cin>>profit;
    items.push_back({weight,profit});
    cout<<endl;

    Item it;
    it.weight = weight;
    it.profit = profit;
    it.ratio = (double)profit / weight;
    detailedItems.push_back(it);
  }

  sort(detailedItems.begin(), detailedItems.end(), compare);

  float totalWeight=0;
  float totalProfit=0;
  float weightLeftInBag=capacity;

  cout << "\nSolution based on profit/weight ratio (Greedy Approch) ->\n";

  for(int i=0;i<detailedItems.size();i++){
    if(weightLeftInBag!=0){

      if(weightLeftInBag-detailedItems[i].weight>0){
        totalProfit+=detailedItems[i].profit;
        totalWeight+=detailedItems[i].weight;
        weightLeftInBag-=detailedItems[i].weight;
      }
      else{
        totalProfit+=((weightLeftInBag/detailedItems[i].weight)*detailedItems[i].profit);
        totalWeight+=weightLeftInBag;
        weightLeftInBag=0;
      }
    }
  }

  cout << "\nTotal Profit = " << totalProfit << "\n\n";

  return 0;
}
