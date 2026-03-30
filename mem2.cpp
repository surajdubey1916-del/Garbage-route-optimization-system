#include <vector>
#include <cmath>
#include "bin.h"
using namespace std;

double distance(Bin a, Bin b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

vector<Bin> addDepot(vector<Bin>& bins) {
    vector<Bin> newBins;

    // Depot at (0,0)
    newBins.push_back({-1, 0, 0, 0});

    for (auto b : bins) {
        newBins.push_back(b);
    }

    return newBins;
}

vector<vector<double>> buildGraph(vector<Bin>& bins) {
    int n = bins.size();
    vector<vector<double>> graph(n, vector<double>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = distance(bins[i], bins[j]);
        }
    }
    return graph;
}

vector<double> Dijkstra(int s, vector<vector<double>>& graph) {
    int n = graph.size();
    vector<double> dist(n, 1e9);
    vector<bool> visited(n, false);

    dist[s] = 0;

    for (int i = 0; i < n; i++) {
        int u = -1;
        for (int j = 0; j < n; j++) {
            if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
                u = j;
            }
        }

        visited[u] = true;

        for (int v = 0; v < n; v++) {
            if (dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    return dist;
}

vector<vector<double>> buildShortestMatrix(vector<vector<double>>& graph) {
    int n = graph.size();
    vector<vector<double>> shortMat(n, vector<double>(n));

    for (int i = 0; i < n; i++) {
        vector<double> dist = Dijkstra(i, graph);
        for (int j = 0; j < n; j++) {
            shortMat[i][j] = dist[j];
        }
    }

    return shortMat;
}