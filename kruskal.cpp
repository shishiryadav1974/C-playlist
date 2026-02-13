#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int u, v, weight;
};

// Comparator function to sort edges based on weight
bool compareEdges(Edge a, Edge b) {
    return a.weight < b.weight;
}

class DisjointSet {
public:
    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int u) {
        if (parent[u] != u) {
            parent[u] = find(parent[u]); // Path compression
        }
        return parent[u];
    }

    void unionSets(int u, int v) {
        int rootU = find(u);
        int rootV = find(v);

        if (rootU != rootV) {
            // Union by rank
            if (rank[rootU] > rank[rootV]) {
                parent[rootV] = rootU;
            } else if (rank[rootU] < rank[rootV]) {
                parent[rootU] = rootV;
            } else {
                parent[rootV] = rootU;
                rank[rootU]++;
            }
        }
    }

private:
    vector<int> parent, rank;
};

void kruskal(int numVertices, vector<Edge>& edges) {
    // Sort edges based on weight
    sort(edges.begin(), edges.end(), compareEdges);

    DisjointSet ds(numVertices);
    vector<Edge> mst; // To store the result MST
    int totalCost = 0;

    for (const Edge& edge : edges) {
        if (ds.find(edge.u) != ds.find(edge.v)) {
            ds.unionSets(edge.u, edge.v);
            mst.push_back(edge);
            totalCost += edge.weight;
        }
    }

    // Output the edges in the MST and the total cost
    cout << "Edges in the Minimum Spanning Tree:\n";
    for (const Edge& edge : mst) {
        cout << edge.u << " -- " << edge.v << " == " << edge.weight << endl;
    }
    cout << "Total cost of MST: " << totalCost << endl;
}

int main() {
    int numVertices, numEdges;
    cout << "Enter number of vertices and edges: ";
    cin >> numVertices >> numEdges;

    vector<Edge> edges(numEdges);
    cout << "Enter edges in the format (u v weight):\n";
    for (int i = 0; i < numEdges; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;
    }

    kruskal(numVertices, edges);

    return 0;
}