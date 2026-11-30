
#include <iostream>
using namespace std;

#define MAX 10

int findParent(int parent[], int v) {
    while (parent[v] != v)
        v = parent[v];

    return v;
}

void kruskal(int graph[MAX][MAX], int n) {
    int edgeU[MAX * MAX], edgeV[MAX * MAX], edgeW[MAX * MAX];
    int parent[MAX];
    int edgeCount = 0;

    // Initialize parent array
    for (int i = 0; i < n; i++)
        parent[i] = i;

    // Extract edges from adjacency matrix
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (graph[i][j] != 0) {
                edgeU[edgeCount] = i;
                edgeV[edgeCount] = j;
                edgeW[edgeCount] = graph[i][j];
                edgeCount++;
            }
        }
    }

    // Sort edges using Bubble Sort
    for (int i = 0; i < edgeCount - 1; i++) {
        for (int j = 0; j < edgeCount - i - 1; j++) {
            if (edgeW[j] > edgeW[j + 1]) {
                int temp;

                temp = edgeW[j];
                edgeW[j] = edgeW[j + 1];
                edgeW[j + 1] = temp;

                temp = edgeU[j];
                edgeU[j] = edgeU[j + 1];
                edgeU[j + 1] = temp;

                temp = edgeV[j];
                edgeV[j] = edgeV[j + 1];
                edgeV[j + 1] = temp;
            }
        }
    }

    int totalCost = 0;
    int selectedEdges = 0;

    cout << "\nEdges in Minimum Spanning Tree:\n";

    // Select edges without creating cycles
    for (int i = 0; i < edgeCount && selectedEdges < n - 1; i++) {
        int u = edgeU[i];
        int v = edgeV[i];
        int w = edgeW[i];

        int parentU = findParent(parent, u);
        int parentV = findParent(parent, v);

        if (parentU != parentV) {
            cout << u << " - " << v << " : " << w << endl;

            totalCost += w;
            selectedEdges++;

            parent[parentU] = parentV;
        }
    }

    if (selectedEdges != n - 1)
        cout << "\nMST does not exist. Graph is disconnected.";
    else
        cout << "\nTotal MST Cost = " << totalCost;
}

int main() {
    int n;
    int graph[MAX][MAX];

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter adjacency matrix (0 for no edge):\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> graph[i][j];
        }
    }

    kruskal(graph, n);

    return 0;
}
