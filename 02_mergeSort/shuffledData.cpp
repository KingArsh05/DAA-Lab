#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>
#include <string>
#include <algorithm> // shuffle
#include <random>    // random_device, mt19937
#include <chrono>

using namespace std;
using namespace std::chrono;

struct Student {
    string SID;
    string URN;
    string CRN;
    string Name;
};

int main() {
    auto start = high_resolution_clock::now();

    ifstream in("01_binarySearch/data.csv"); // input CSV
    if (!in.is_open()) {
        cout << "Error: Could not open data.csv" << endl;
        return 1;
    }

    string line;
    getline(in, line); // skip header

    vector<Student> students;
    while (getline(in, line)) {
        stringstream ss(line);
        string SID, URN, CRN, Name;
        getline(ss, SID, ',');
        getline(ss, URN, ',');
        getline(ss, CRN, ',');
        getline(ss, Name, ',');
        students.push_back({SID, URN, CRN, Name});
    }
    in.close();

    // Shuffle the student data
    random_device rd;
    mt19937 g(rd());
    shuffle(students.begin(), students.end(), g);

    // Output shuffled data to console
    cout << "SID,URN,CRN,Name\n";
    for (auto &s : students) {
        cout << s.SID << "," << s.URN << "," << s.CRN << "," << s.Name << "\n";
    }

    // Optional: write shuffled data to new CSV
    ofstream out("01_binarySearch/shuffled_data.csv");
    out << "SID,URN,CRN,Name\n";
    for (auto &s : students) {
        out << s.SID << "," << s.URN << "," << s.CRN << "," << s.Name << "\n";
    }
    out.close();

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<nanoseconds>(end - start);
    cout << "\nTime taken: " << duration.count() << " ns" << endl;

    return 0;
}
