#include <vector>
#include <limits>
using namespace std;

// GREEDY TSP (Nearest Neighbour)
vector<int> greedy(vector<vector<double>>& matrix) {

    int n = matrix.size();
    vector<bool> visited(n, false);
    vector<int> route;

    int current = 0;  // depot
    visited[current] = true;
    route.push_back(current);

    for (int count = 1; count < n; count++) {

        int nearest = -1;
        double min_dist = numeric_limits<double>::max();

        for (int i = 0; i < n; i++) {

            if (!visited[i] && matrix[current][i] < min_dist) {
                min_dist = matrix[current][i];
                nearest = i;
            }
        }

        if (nearest == -1) break;

        route.push_back(nearest);
        visited[nearest] = true;
        current = nearest;
    }

    // return to depot ONLY if route has more than depot
    if (route.size() > 1) {
        route.push_back(0);
    }

    return route;
}

// ROUTE COST
double routeCost(vector<int>& route, vector<vector<double>>& matrix) {

    double cost = 0;

    for (int i = 0; i < route.size() - 1; i++) {
        cost += matrix[route[i]][route[i + 1]];
    }

    return cost;
}