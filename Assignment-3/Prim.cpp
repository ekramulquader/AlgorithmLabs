
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    int V = 5;

    // Adjacency matrix
    vector<vector<int>> graph = {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };

    vector<int> key(V, 999999);
    vector<bool> mst(V, false);
    vector<int> parent(V, -1);

    // Start from vertex 0
    key[0] = 0;

    for (int count = 0; count < V; count++) {

        int u = -1;

        // Find minimum key among unvisited vertices
        for (int i = 0; i < V; i++) {

            if (!mst[i] && (u == -1 || key[i] < key[u])) {
                u = i;
            }
        }

        // Include vertex in MST
        mst[u] = true;

        // Update adjacent vertices
        for (int v = 0; v < V; v++) {

            if (graph[u][v] != 0 &&
                !mst[v] &&
                graph[u][v] < key[v]) {

                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    // Print MST
    int totalWeight = 0;

    cout << "Edges in MST:\n";

    for (int i = 1; i < V; i++) {

        cout << parent[i] << " - " << i
             << " : " << key[i] << endl;

        totalWeight += key[i];
    }

    cout << "Minimum MST Weight: " << totalWeight;

    return 0;
}
