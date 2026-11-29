
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure to store edges
struct Edge {
    int u, v, weight;
};

// Sort edges by ascending weight
bool compare(Edge a, Edge b) {
    return a.weight < b.weight;
}

// Disjoint Set Union
vector<int> parent, rankSet;

// Find parent with path compression
int findParent(int node) {

    if (parent[node] == node)
        return node;

    return parent[node] = findParent(parent[node]);
}

// Merge two sets
void unionSet(int u, int v) {

    u = findParent(u);
    v = findParent(v);

    if (u == v)
        return;

    if (rankSet[u] < rankSet[v]) {
        parent[u] = v;
    }
    else if (rankSet[u] > rankSet[v]) {
        parent[v] = u;
    }
    else {
        parent[v] = u;
        rankSet[u]++;
    }
}

int main() {

    int V = 4;
    int E = 5;

    vector<Edge> edges = {
        {0, 1, 10},
        {0, 2, 6},
        {0, 3, 5},
        {1, 3, 15},
        {2, 3, 4}
    };

    // Step 1: Sort edges by weight
    sort(edges.begin(), edges.end(), compare);

    // Step 2: Initialize DSU
    parent.resize(V);
    rankSet.resize(V, 0);

    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }

    int totalWeight = 0;
    int edgeCount = 0;

    // Step 3: Process edges greedily
    for (int i = 0; i < E; i++) {

        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].weight;

        // Check if adding edge creates a cycle
        if (findParent(u) != findParent(v)) {

            cout << u << " - " << v
                 << " : " << w << endl;

            totalWeight += w;

            unionSet(u, v);

            edgeCount++;

            if (edgeCount == V - 1)
                break;
        }
    }

    cout << "Minimum Spanning Tree Weight: "
         << totalWeight << endl;

    return 0;
}
