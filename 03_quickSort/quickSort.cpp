#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
using namespace std;
using namespace std::chrono;

int partition(vector<int> &v, int low, int high){
  int pivot = v[high];
  int i = low - 1;

  for (int j = low; j < high; j++){
    if (v[j] < pivot){
      i++;
      swap(v[i], v[j]);
    }
  }
  swap(v[i + 1], v[high]);
  return i + 1;
}

void quickSort(vector<int> &v, int low, int high){
  if (low < high){
    int pi = partition(v, low, high);
    quickSort(v, low, pi - 1);
    quickSort(v, pi + 1, high);
  }
}

int main(){

  auto start = high_resolution_clock::now();

  vector<int> v;
  vector<string> studentDetail;
  string fileData;

  ifstream in("03_quickSort/data.csv");
  if (!in.is_open()){
    cout << "Error: Could not open data.csv" << endl;
    return 1;
  }

  int lineNo = 0;
  while (getline(in, fileData)){
    stringstream ss(fileData);
    string cell;
    vector<string> parts;

    while (getline(ss, cell, ',')){
      parts.push_back(cell);
    }

    for (int i = 1; i < parts.size() && lineNo != 0; i++){
      if (i == 1){
        int urn = stoi(parts[i]);
        v.push_back(urn);
      }
    }
    lineNo++;
  }
  in.close();

  cout << "\n\nArray Before Sorting = ";
  for (int i = 0; i < v.size(); i++){
    cout << v[i] << " ";
  }

  quickSort(v, 0, v.size() - 1);

  cout << "\n\nArray After Sorting = ";
  for (int i = 0; i < v.size(); i++){
    cout << v[i] << " ";
  }

  cout << "\n\n";

  auto end = high_resolution_clock::now();
  auto duration = duration_cast<nanoseconds>(end - start);
  cout << "Time taken: " << duration.count() << " ns\n\n";

  return 0;
}
