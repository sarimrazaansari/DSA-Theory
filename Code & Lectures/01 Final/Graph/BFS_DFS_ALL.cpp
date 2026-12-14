#include <iostream>
using namespace std;

#define MAXV 10
#define MAXE 20


class Node{
    public:
        int vertex;
        int weight;
        Node* next;

        Node(int v, int w):vertex(v),weight(w),next(nullptr){}
};


class Graph{
    int vertex;
    int edge;

    int adjMatrix[MAXV][MAXV];
    int incMatrix[MAXV][MAXE];
    Node* adjList[MAXV];

    //for BFS AND DFS
    bool visited[MAXV];


    void insertAdjency(Node*& source, int v, int w){
        if(source==nullptr){
            source=new Node(v,w);
            return;
        }

        Node* temp=source;
        while(temp->next)
            temp=temp->next;
        temp->next=new Node(v,w);

    }

    void DFS(int current) {
        visited[current] = true;
        cout << current << " ";

        Node* temp = adjList[current];

        while(temp != nullptr) {
            int next = temp->vertex;

            if(visited[next]==false)
                DFS(next);

            temp = temp->next;
        }
    }

public:
    Graph(int v){
        edge=0;
        vertex=v;

        for(int i=0; i<MAXV; i++){
            adjList[i]=nullptr;

            for(int j=0; j<MAXV; j++)
                adjMatrix[i][j]=0;
        }   

        for(int i=0; i<MAXV; i++)
            for(int j=0; j<MAXE; j++)
                incMatrix[i][j]=0;

    }

    

    void addEdge(int source, int dest, int weight){
        adjMatrix[source][dest]=1;
        adjMatrix[dest][source]=1;

        incMatrix[source][edge]=1;
        incMatrix[dest][edge]=1;

        insertAdjency(adjList[source],dest,weight);
        insertAdjency(adjList[dest],source,weight);
        edge++;
    }

    void BFS(int start){
        for (int i = 0; i < vertex; i++)
        {
            visited[i]=false;
        }

        int queue[MAXV]; int front=0,rear=0;

        queue[rear++]=start;
        visited[start]=true;

        while (front<rear){
            int current=queue[front++];
            cout<<current<<" ";

            Node* temp = adjList[current];

            while(temp!=nullptr){
                int next= temp->vertex;

                if (visited[next]==false){
                    visited[next]=true;
                    queue[rear++]=next;
                }
                temp=temp->next;
            
            }

        }
        
        cout<<endl;
    } 

    void startDFS(int start) {
        for(int i = 0; i < vertex; i++)
            visited[i] = false;

        cout << "DFS: ";
        DFS(start);
        cout << endl;
    }
    
};

int main() {
    Graph g(5);

    g.addEdge(0, 1, 5);
    g.addEdge(0, 2, 3);
    g.addEdge(1, 3, 7);
    g.addEdge(1, 4, 8);
    g.addEdge(2, 4, 6);

    g.startDFS(0);
    g.BFS(0);

    return 0;
}