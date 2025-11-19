#include <iostream>
#include <vector>
using namespace std;

void printSubset(const vector<int> &subset) {
    cout << "Subset found: ";
    for (int num : subset)
        cout << num << " ";
    cout << endl;
}

bool subsetSumUtil(vector<int> &arr, int target, int index, vector<int> &currentSubset, bool &foundAny) {

    if (target == 0) {
        printSubset(currentSubset);
        foundAny = true;
        return false;
    }

    if (index >= arr.size() || target < 0)
        return false;

    currentSubset.push_back(arr[index]);
    subsetSumUtil(arr, target - arr[index], index + 1, currentSubset, foundAny);

    currentSubset.pop_back();

    subsetSumUtil(arr, target, index + 1, currentSubset, foundAny);

    return false;
}

int main() {
    int n, target;

    cout << "\n\nEnter number of elements: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter the elements:\n";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "Enter target sum: ";
    cin >> target;

    vector<int> currentSubset;
    bool foundAny = false;

    subsetSumUtil(arr, target, 0, currentSubset, foundAny);

    if (!foundAny)
        cout << "No subset found with sum " << target <<"\n\n";

    cout<<"\n\n";
    return 0;
}
