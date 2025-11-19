#include<iostream>
#include<vector>
#include<fstream>
#include<sstream>
#include<string>
#include<chrono>
using namespace std;
using namespace std::chrono;
void merge(vector<int>& v,int s,int mid,int e){
  vector<int> temp;
  int i=s,j=mid+1;
  while(i<=mid && j<=e){
    if(v[i]<v[j]){
      temp.push_back(v[i]);
      i++;
    }
    else{
      temp.push_back(v[j]);
      j++;
    }
  }
  while(i<=mid){
    temp.push_back(v[i]);
    i++;
  }
  while(j<=e){
    temp.push_back(v[j]);
    j++;
  }
  for(int i=0;i<temp.size();i++){
    v[i+s]=temp[i];
  } 
}
void mergeSort(vector<int>& v,int s,int e){
  if(s<e){
    int mid=s+(e-s)/2;
    mergeSort(v,s,mid);
    mergeSort(v,mid+1,e);
    merge(v,s,mid,e);
  }
}
int main(){

  auto start = high_resolution_clock::now();

  vector<int> v;
  vector<string> studentDetail;
  string fileData;

  ifstream in("02_mergeSort/data.csv");

  if (!in.is_open()) {
    cout << "Error: Could not open data.csv" << endl;
    return 1;
  }

  int lineNo = 0;
  while(getline(in,fileData)){
    stringstream ss(fileData);
    string cell;
    vector<string> parts;

    while (getline(ss, cell, ',')) {
      parts.push_back(cell);
    }

    for(int i=1;i<parts.size() && lineNo!=0;i++){
      if(i==1){
        int urn = stoi(parts[i]);
        v.push_back(urn);
      }
    }
    lineNo++;
  }

  cout<<"\n\nArray Before Sorting = ";
  for(int i=0;i<v.size();i++){
    cout<<v[i]<<" ";
  }
  mergeSort(v,0,v.size()-1);

  cout<<"\n\nArray After Sorting = ";
  for(int i=0;i<v.size();i++){
    cout<<v[i]<<" ";
  }

  cout<<"\n\n";

  auto end = high_resolution_clock::now();
  auto duration = duration_cast<nanoseconds>(end - start);
  cout << "Time taken: " << duration.count() << " ns\n\n" << endl;

  return 0;
}