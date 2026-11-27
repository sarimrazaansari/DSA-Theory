#include <iostream>
using namespace std;

class Graph{
    static const int MAX = 10;
    int adjency[MAX][MAX];
    bool visited[MAX];
    int vertices;

    void DFSRecursion(int current){
        visited[current]=true;
        cout<<current<<" ";

        for (int i = 0; i < vertices; i++)
        {
            if(adjency[current][i]==1 && visited[i]==false){
                DFSRecursion(i);
            }
        }
        
    }

    public:
        Graph(int ver){
            vertices = ver;

            for (int i = 0; i < vertices; i++){
                visited[i]=false;
                for(int j=0; j<vertices; j++){
                    adjency[i][j]=0;
                }
            }
            
        }


        void addEdge(int i, int j){ //undirected
            adjency[i][j]=1;
            adjency[j][i]=1;
        }

        void BFS(int start){
            for (int i = 0; i < vertices; i++)
            {
                visited[i]=false;
            }

            int queue[MAX]; int front=0,rear=0;

            queue[rear++]=start;
            visited[start]=true;

            while(front<rear){
                int current=queue[front++];
                cout<<current <<" ";

                for(int i=0 ; i<vertices; i++){
                    if(adjency[current][i]==1 && visited[i]==false){
                        visited[i]=true;
                        queue[rear++]=i;
                    }
                }
            }
            
        }

        void DFS(int start){
            for (int i = 0; i < vertices; i++)
            {
                visited[i]=false;
            }

            DFSRecursion(start);
            
        }

};

int main()
{
    Graph graph(6);
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(1, 4);
    graph.addEdge(2, 5);

    cout << endl
         << "BFS Traversal: ";

    graph.BFS(0);

    cout << endl
         << "DFS Traversal: ";

    graph.DFS(0);

    return 0;
}