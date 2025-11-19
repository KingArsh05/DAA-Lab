#include<iostream>
#include<vector>
#include <sstream>
#include <fstream>
#include <string>
#include <chrono>
using namespace std;
using namespace std::chrono;
int binarySearch(vector<int>& v,int s,int e,int target){
  int mid=(s+e)/2;
  while(s<=e){
    if(v[mid]>target){
      e=mid-1;
      mid=(s+e)/2;
    }
    else if(v[mid]<target){
      s=mid+1;
      mid=(s+e)/2;
    }
    else{
      return mid;
    }
  }

  return -1;
}
int main(){
  int target;
  cout<<"\n\nEnter Targeted Value you wanna find = ";
  cin>>target;

  auto start = high_resolution_clock::now();

  vector<int> v;
  vector<string> studentDetail;
  string fileData;

  ifstream in("01_binarySearch/data.csv");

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
        
        if(urn==target){
          studentDetail = parts;
        }
      }
    }

    lineNo++;
  }

  int resultantIndex = binarySearch(v,0,v.size()-1,target);

  cout<<"Required Index = "<<resultantIndex<<endl;
  cout<<"Student Details: \n";
  cout<<"Student Id = "<<studentDetail[0]<<endl;
  cout<<"Student Name = "<<studentDetail[3]<<endl;
  cout<<"Student URN = "<<studentDetail[1]<<endl;
  cout<<"Student CRN = "<<studentDetail[2]<<endl;

  auto end = high_resolution_clock::now();
  auto duration = duration_cast<nanoseconds>(end - start);
  cout << "Time taken: " << duration.count() << " ns\n\n" << endl;
  return 0;
}