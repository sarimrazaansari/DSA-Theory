#include <iostream>
using namespace std;
#include <limits.h>

#define V 9

//distance[] -> array of shortest distance 
//explored[] -> array of vertices that are explored or not
//if any is explored that means its shortest is alr found

int minDist(int* distance, bool* explored){
    int min=INT_MAX;
    int smallestVertex;

    for (int v = 0; v < V; v++){
        if(explored[v]==false && distance[v]<min){
            min=distance[v]; 
            smallestVertex=v;
        }
    }
    return smallestVertex;  
}

void show(int* distance){
    cout << "Vertex \t Distance from Source" << endl;
    for (int v = 0; v < V; v++){
        cout<<v<<"\t\t\t\t"<<distance[v]<<endl;
    }
}

void dijkstra(int graph[V][V],int source){

    int distance[V];
    bool explored[V];

    for (int i = 0; i < V; i++)
    {
        distance[i]=INT_MAX;
        explored[i]=false;
    }

    distance[source]=0;


    for (int count = 0; count < V-1; count++){
        
        int u=minDist(distance,explored);
        
        explored[u]=true;

        for (int v = 0; v < V; v++){
            
            if(!explored[v] &&
                graph[u][v] &&
                distance[u] != INT_MAX &&
                distance[u]+ graph[u][v] < distance[v]
                )
                    distance[v]=distance[u]+graph[u][v];

        }

    }

    show(distance);

}

int main()
{

	/* Let us create the example graph discussed above */
	int graph[V][V] = { { 0, 4, 0, 0, 0, 0, 0, 8, 0 },
						{ 4, 0, 8, 0, 0, 0, 0, 11, 0 },
						{ 0, 8, 0, 7, 0, 4, 0, 0, 2 },
						{ 0, 0, 7, 0, 9, 14, 0, 0, 0 },
						{ 0, 0, 0, 9, 0, 10, 0, 0, 0 },
						{ 0, 0, 4, 14, 10, 0, 2, 0, 0 },
						{ 0, 0, 0, 0, 0, 2, 0, 1, 6 },
						{ 8, 11, 0, 0, 0, 0, 1, 0, 7 },
						{ 0, 0, 2, 0, 0, 0, 6, 7, 0 } };

	// Function call
	dijkstra(graph, 0);

	return 0;
}



