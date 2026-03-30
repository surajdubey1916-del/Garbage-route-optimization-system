#include <iostream>
#include <vector>
#include <ctime>
#include "bin.h"
using namespace std;

// declarations
vector<Bin> loadBinsFromFile();
void saveBinsToFile(vector<Bin>&);

vector<Bin> filterBins(vector<Bin>&);
void sortByPriority(vector<Bin>&);

vector<Bin> addDepot(vector<Bin>&);
vector<vector<double>> buildGraph(vector<Bin>&);
vector<vector<double>> buildShortestMatrix(vector<vector<double>>&);

vector<int> greedy(vector<vector<double>>&);
void updateBins(vector<Bin>&, vector<int>&, vector<Bin>&);

int main() {

    srand(time(0)); // using random
    vector<Bin> allBins = loadBinsFromFile();
    vector<Bin> bins = loadBinsFromFile();

    cout << "Loaded bins: " << bins.size() << endl;

    for (auto b : bins) {
        cout << b.id << " "
             << b.x << " "
             << b.y << " "
             << b.fill_level << endl;
    }
    // Filtering bins 
    vector<Bin> filtered = filterBins(allBins);

    if(filtered.size() == 0){
    vector<int> emptyRoute;

    updateBins(allBins, emptyRoute, filtered);
    saveBinsToFile(allBins);

    // Printing all the bins for frontend
    for (auto b : allBins) {
        cout << b.id << " "
             << b.x << " "
             << b.y << " "
             << b.fill_level << endl;
    }

    cout << "\nRoute: ";
    cout << "\n";

    return 0;
}

    // Sorting bind
    sortByPriority(filtered);

    // Adding depot
    vector<Bin> working = addDepot(filtered);

    // building graph
    vector<vector<double>> graph = buildGraph(working);
    vector<vector<double>> shortMat = buildShortestMatrix(graph);

    // finding optimzed route
    vector<int> route = greedy(shortMat);

    // Printing route
    cout << "\nRoute: ";
    for (int i : route) {
        if(i == 0) cout << "Depot ";
        else cout << filtered[i-1].id << " ";
    }

    // Update bins
    updateBins(allBins, route, filtered);

    // Save back to file
    saveBinsToFile(allBins);

    cout << "\n\nUpdated bin data saved to file.\n";

    return 0;
}