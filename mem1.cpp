#include <iostream>
#include <vector>
#include "bin.h"
using namespace std;

// FILTER bins above threshold (FIXED LOGIC)
vector<Bin> filterBins(vector<Bin>& bins) {
    vector<Bin> filtered;

    int threshold = 70;  // fixed system threshold

    for (const auto &b : bins) {
        if (b.fill_level >= threshold) {
            filtered.push_back(b);
        }
    }

    return filtered;
}

// SORT by priority (higher fill first)
void sortByPriority(vector<Bin>& bins) {

    int n = bins.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (bins[j].fill_level < bins[j + 1].fill_level) {
                swap(bins[j], bins[j + 1]);
            }
        }
    }
}