#include <fstream>
#include <vector>
#include <iostream>
#include "bin.h"
using namespace std;

// READ from file
vector<Bin> loadBinsFromFile() {

    vector<Bin> bins;
    ifstream file("bins.txt", ios::in); // FIXED: stable path

    if (!file.is_open()) {
        cout << "Error: bins.txt not found\n";
        return bins;
    }

    Bin b;
    while (file >> b.id >> b.x >> b.y >> b.fill_level) {
        bins.push_back(b);
    }

    file.close();
    return bins;
}

// WRITE to file
void saveBinsToFile(vector<Bin>& bins) {

    ofstream file("bins.txt", ios::out); // FIXED: stable path

    if (!file.is_open()) {
        cout << "Error: cannot write bins.txt\n";
        return;
    }

    for (auto &b : bins) {
        file << b.id << " "
             << b.x << " "
             << b.y << " "
             << b.fill_level << "\n";
    }

    file.close();
}