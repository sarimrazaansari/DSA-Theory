
#include <iostream>
using namespace std;

#define MAXV 10
#define MAXE 20

class Edge {
    public:
        int u, v, weight;
};

class Graph {

    int vertices, edges;
    Edge edgeList[MAXE];

    int findParent(int parent[], int v) {
        if(parent[v] == v)
            return v;

        return parent[v] = findParent(parent, parent[v]);
    }

public:
    Graph(int v) {
        vertices = v;
        edges = 0;
    }

    void addEdge(int u, int v, int weight) {
        if(edges >= MAXE) return;

        edgeList[edges].u = u;
        edgeList[edges].v = v;
        edgeList[edges].weight = weight;

        edges++;
    }

    void Kruskal() {
        int parent[MAXV];

        for(int i = 0; i < vertices; i++)
            parent[i] = i;

        // Sort edges by weight (ascending)
        for(int i = 0; i < edges - 1; i++) {
            for(int j = 0; j < edges - i - 1; j++) {
                if(edgeList[j].weight > edgeList[j + 1].weight) {
                    swap(edgeList[j],edgeList[j+1]);
                }
            }
        }

        int count = 0;
        int cost = 0;

        cout << "Kruskal's MST:\n";

        for(int i = 0; i < edges && count < vertices - 1; i++) {
            int u = edgeList[i].u;
            int v = edgeList[i].v;
            int w = edgeList[i].weight;

            int parentU = findParent(parent, u);
            int parentV = findParent(parent, v);

            // Select edge only if it doesn't create a cycle
            if(parentU != parentV) {
                cout << u << " - " << v << " : " << w << endl;

                parent[parentU] = parentV;

                cost += w;
                count++;
            }
        }

        if(count != vertices - 1) {
            cout << "MST does not exist\n";
            return;
        }

        cout << "Total MST Cost: " << cost << endl;
    }
};

int main() {
    Graph g(5);

    g.addEdge(0, 1, 2);
    g.addEdge(0, 3, 6);
    g.addEdge(1, 2, 3);
    g.addEdge(1, 3, 8);
    g.addEdge(1, 4, 5);
    g.addEdge(2, 4, 7);
    g.addEdge(3, 4, 9);

    g.Kruskal();

    return 0;
}
