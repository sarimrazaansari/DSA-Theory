
#include <iostream>
using namespace std;

//undirected weighted graph
class Graph {
    static const int MAX_V = 10;
    static const int MAX_E = 45;

    int adjMatrix[MAX_V][MAX_V];
    int incMatrix[MAX_V][MAX_E];

    class Node {
    public:
        int vertex;
        int weight;
        Node* next;

        Node(int v, int w) {
            vertex = v;
            weight = w;
            next = NULL;
        }
    };

    Node* adjList[MAX_V];

    int vertices;
    int edges;

    // Adds a neighbor to the end of a vertex's linked list.
    void insertNode(Node*& head, int v, int w) {
        Node* newNode = new Node(v, w);

        if (head == NULL) {
            head = newNode;
            return;
        }

        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

public:
    // Initializes matrices and empty adjacency lists.
    Graph(int v) {
        vertices = v;
        edges = 0;

        for (int i = 0; i < vertices; i++) {    
            adjList[i] = NULL;                  //initialize adjency list

            for (int j = 0; j < vertices; j++)   
                adjMatrix[i][j] = 0;            //initialize adjency matrix

            for (int j = 0; j < MAX_E; j++)
                incMatrix[i][j] = 0;            //initialize incident matrix
        }
    }

    // Adds an undirected weighted edge to all three representations.
    void addEdge(int u, int v, int w) {
        if (u < 0 || u >= vertices ||
            v < 0 || v >= vertices ||
            u == v || w <= 0 || edges >= MAX_E) {
            cout << "Invalid edge!\n";
            return;
        }

        // Adjacency matrix: stores the edge weight.
        adjMatrix[u][v] = w;
        adjMatrix[v][u] = w;

        // Incidence matrix: marks both endpoints of this edge.
        incMatrix[u][edges] = 1;
        incMatrix[v][edges] = 1;

        // Adjacency list: stores each endpoint as the other's neighbor.
        insertNode(adjList[u], v, w);
        insertNode(adjList[v], u, w);

        edges++;
    }

    void displayMatrix() {
        cout << "\nADJACENCY MATRIX\n    ";

        for (int i = 0; i < vertices; i++)
            cout << i << " ";
        cout << endl;

        for (int i = 0; i < vertices; i++) {
            cout << i << " : ";

            for (int j = 0; j < vertices; j++)
                cout << adjMatrix[i][j] << " ";

            cout << endl;
        }
    }

    void displayIncidenceMatrix() {
        cout << "\nINCIDENCE MATRIX\n    ";

        for (int i = 0; i < edges; i++)
            cout << "E" << i << " ";
        cout << endl;

        for (int i = 0; i < vertices; i++) {
            cout << i << " : ";

            for (int j = 0; j < edges; j++)
                cout << incMatrix[i][j] << "  ";

            cout << endl;
        }
    }

    void displayList() {
        cout << "\nADJACENCY LIST\n";

        for (int i = 0; i < vertices; i++) {
            cout << i << " : ";

            Node* temp = adjList[i];

            while (temp != NULL) {
                cout << "(" << temp->vertex
                     << ", W=" << temp->weight << ") -> ";

                temp = temp->next;
            }

            cout << "NULL\n";
        }
    }

    // Frees all dynamically allocated linked-list nodes.
    ~Graph() {
        for (int i = 0; i < vertices; i++) {
            Node* temp = adjList[i];

            while (temp != NULL) {
                Node* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }
};

int main() {
    Graph graph(4);

    graph.addEdge(0, 1, 5);
    graph.addEdge(0, 2, 3);
    graph.addEdge(1, 2, 7);
    graph.addEdge(2, 3, 10);

    graph.displayMatrix();
    graph.displayIncidenceMatrix();
    graph.displayList();

    return 0;
}
