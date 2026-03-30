#include "bin.h"
#include <vector>
#include <cstdlib>
using namespace std;

void updateBins(vector<Bin>& allBins,
                vector<int>& route,
                vector<Bin>& filtered) {

    // mark collected bins = 0
    for (int i = 0; i < route.size(); i++) {

        int idx = route[i];
        if (idx == 0) continue; // depot

        int realId = filtered[idx - 1].id;

        for (auto &b : allBins) {
            if (b.id == realId) {
                b.fill_level = 0;
                break;
            }
        }
    }

    // increase only uncollected bins
    for (auto &b : allBins) {

        // skip freshly collected bins
        bool collected = false;

        for (int i = 0; i < route.size(); i++) {
            int idx = route[i];
            if (idx == 0) continue;

            int realId = filtered[idx - 1].id;

            if (b.id == realId) {
                collected = true;
                break;
            }
        }

        if (!collected) {
            int inc = rand() % 15 + 1;  // small realistic increase
            b.fill_level += inc;

            if (b.fill_level > 100)
                b.fill_level = 100;
        }
    }
}