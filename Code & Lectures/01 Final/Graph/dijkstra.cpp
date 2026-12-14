#include <iostream>
using namespace std;

#define V 7
#define INF 9999

int minDistance(int* distance, bool* explored){
    int min=INF;
    int smallestVertex;

    for (int v = 0; v < V; v++)
    {
        if(!explored[v] && distance[v]<min){
            min=distance[v];
            smallestVertex=v;
        }
    }
    return smallestVertex;

}

void show(int* distance){
    cout << "Vertex \t Distance from Source" << endl;
    string ABC= "ABCDEFG";
    for (int v = 0; v < V; v++){
        cout<<ABC[v]<<"\t\t\t\t"<<distance[v]<<endl;
    }
}

void dijkstra(int graph[V][V],int source){

    int distance[V];
    bool explored[V];

    for (int i = 0; i < V; i++)
    {
        distance[i]= INF;
        explored[i]=false;
    }

    distance[source]=0;

    for (int count = 0; count < V-1; count++)
    {
        int u =minDistance(distance, explored);
        explored[u]=true;
        
        for (int v = 0; v < V; v++){
            if (!explored[v] &&
                graph[u][v] &&
                graph[u][v]+distance[u]<distance[v])
            {
                distance[v]=graph[u][v]+distance[u];
            }
            
        }
        

    }
    
    show(distance);

}

int main()
{

	/* Let us create the example graph discussed above */
	int graph[V][V] = { { 0, 2, 0, 1, 0, 0, 0 },
						{ 0, 0, 0, 3, 10, 0, 0 },
						{ 4, 0, 0, 0, 0, 5, 0},
						{ 0, 0, 2, 0, 2, 8, 4 },
						{ 0, 0, 0, 0, 0, 0, 6},
						{ 0, 0, 0, 0, 0, 0, 0 },
						{ 0, 0, 0, 0, 0, 1, 0 } };

	// Function call
	dijkstra(graph, 0);

	return 0;
}