
#include <iostream>
using namespace std;

class Graph {
    static const int MAXV = 10;
    static const int MAXE = 20;

    class Node {
    public:
        int vertex, weight;
        Node* next;

        Node(int v, int w) {
            vertex = v;
            weight = w;
            next = nullptr;
        }
    };

    int vertices, edges;
    bool directed, weighted;

    int adjMatrix[MAXV][MAXV];
    Node* adjList[MAXV];

    int incMatrix[MAXV][MAXE];
    int edgeWeight[MAXE];

    bool visited[MAXV];

    // DFS using recursion
    void DFS(int current) {
        visited[current] = true;
        cout << current << " ";

        Node* temp = adjList[current];

        while (temp != nullptr) {
            int next = temp->vertex;

            if (!visited[next])
                DFS(next);

            temp = temp->next;
        }
    }

public:
    Graph(int v, bool d, bool w) {
        vertices = v;
        edges = 0;
        directed = d;
        weighted = w;

        for (int i = 0; i < MAXV; i++) {
            adjList[i] = nullptr;
            visited[i] = false;

            for (int j = 0; j < MAXV; j++)
                adjMatrix[i][j] = 0;
        }

        for (int i = 0; i < MAXV; i++)
            for (int j = 0; j < MAXE; j++)
                incMatrix[i][j] = 0;
    }

    void addEdge(int u, int v, int weight = 1) {
        if (edges >= MAXE) return;

        int value = weighted ? weight : 1;

        // Adjacency Matrix
        adjMatrix[u][v] = value;

        if (!directed)
            adjMatrix[v][u] = value;

        // Adjacency List
        Node* newNode = new Node(v, value);
        newNode->next = adjList[u];
        adjList[u] = newNode;

        if (!directed) {
            Node* reverseNode = new Node(u, value);
            reverseNode->next = adjList[v];
            adjList[v] = reverseNode;
        }

        // Incidence Matrix
        if (directed) {
            incMatrix[u][edges] = -1;
            incMatrix[v][edges] = 1;
        }
        else {
            incMatrix[u][edges] = 1;
            incMatrix[v][edges] = 1;
        }

        edgeWeight[edges] = value;
        edges++;
    }

    // DFS
    void startDFS(int start) {
        for (int i = 0; i < vertices; i++)
            visited[i] = false;

        cout << "DFS: ";
        DFS(start);
        cout << endl;
    }

    // BFS using manual queue
    void BFS(int start) {
        for (int i = 0; i < vertices; i++)
            visited[i] = false;

        int queue[MAXV];
        int front = 0, rear = 0;

        visited[start] = true;
        queue[rear++] = start;

        cout << "BFS: ";

        while (front < rear) {
            int current = queue[front++];
            cout << current << " ";

            Node* temp = adjList[current];

            while (temp != nullptr) {
                int next = temp->vertex;

                if (!visited[next]) {
                    visited[next] = true;
                    queue[rear++] = next;
                }

                temp = temp->next;
            }
        }

        cout << endl;
    }

    ~Graph() {
        for (int i = 0; i < vertices; i++) {
            Node* temp = adjList[i];

            while (temp != nullptr) {
                Node* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }
};

int main() {
    // Graph(vertices, directed, weighted)
    Graph g(5, false, false);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 4);

    g.startDFS(0);
    g.BFS(0);

    return 0;
}
