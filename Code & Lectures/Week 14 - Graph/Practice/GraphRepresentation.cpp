#include <iostream>
using namespace std;

class Graph{
    static const int MAX_V = 10;
    static const int MAX_E = 45;

    int noOfvertices;   //no of vertices
    int edge;           // for incident matrix 

    int adjMatrix[MAX_V][MAX_E];
    int incMatrix[MAX_V][MAX_E];
    // adjList init below (line 25)

    //for adjency list
    class Node{
        public:
        int vertex; //head
        int weight;
        Node* next; //all adjecent (connected edges)

        Node(int v,int w):vertex(v),weight(w),next(NULL){}
    };

    Node* adjList[MAX_V];

    void insertAdjency(Node*& head, int vertex, int weight){    //this functions tells k head vertex se kis kis ka edge hai
        Node* newNode=new Node(vertex,weight);

        if(head==NULL){ 
            head=newNode;
            return;
        }

        Node* temp = head;
        while(temp!=NULL)
            temp=temp->next;
        temp->next=newNode;
    }

public:

    //initializing all matrix
    Graph(int v):noOfvertices(v),edge(0){
        
        for (int i = 0; i < noOfvertices; i++){
            adjList[noOfvertices]=NULL;       //init adjency list

            for(int j=0; j<noOfvertices; j++){ //init adjencyMatrix
                adjMatrix[i][j]=0;
            }
            for(int j=0; j<MAX_E; j++){      //init incident matrix  | init max cuz we dont know how many or which will be
                incMatrix[i][j]=0;
            }

        }
    };
        
    void addEdge(int source, int dest, int weight){
        if (source < 0 || source >= noOfvertices ||
            dest < 0 || dest >= noOfvertices||
            source == dest || weight <= 0 || edge >= MAX_E) {
            cout << "Invalid edge!\n";
            return;
        }

        // Adjacency matrix: stores the edge weight.
        adjMatrix[source][dest]=1;  
        adjMatrix[dest][source]=1;  //undirected

        // Incidence matrix: marks both endpoints of this edge.
        incMatrix[source][edge]=1;
        incMatrix[dest][edge]=1;    //undirected

        // Adjacency list: stores each endpoint as the other's neighbor.
        insertAdjency(adjList[source],dest,weight);
        insertAdjency(adjList[dest],source,weight);     //undirected

        edge++;
    }

    //now only display is left, which i dont think will be any case :)
};