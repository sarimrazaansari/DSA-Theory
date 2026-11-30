// C++ program for Dijkstra's single source shortest path
// algorithm. The program is for adjacency matrix
// representation of the graph
// undirected-weightated graph
#include <iostream>
using namespace std;
#include <limits.h>

// Number of vertices in the graph
#define V 9

// A utility function to find the vertex with minimum
// distance value, from the set of vertices not yet included
// in shortest path tree

//this function find smallest of unexplored that will utilized in explored coloumn
int minDistance(int dist[], bool sptSet[]) 		//dist[]=Stores the currently known shortest distance from the source to each vertex.
{												//sptSet[]=Stores whether a vertex's shortest distance has been finalized.

	// Initialize
	int min = INT_MAX;		//equivalent to python None
	int min_index;

	for (int v = 0; v < V; v++)
		if (sptSet[v] == false && dist[v] <= min)
			min = dist[v], min_index = v;

	return min_index;
}

// A utility function to print the constructed distance
// array
void printSolution(int dist[])
{
	cout << "Vertex \t Distance from Source" << endl;
	for (int i = 0; i < V; i++)
		cout << i << " \t\t\t\t" << dist[i] << endl;
}

// Function that implements Dijkstra's single source
// shortest path algorithm for a graph represented using
// adjacency matrix representation
void dijkstra(int graph[V][V], int src)
{
	int dist[V];
	bool sptSet[V];

	// Initialize
	for (int i = 0; i < V; i++)
		dist[i] = INT_MAX, sptSet[i] = false;
	// Distance of source vertex from itself is always 0
	dist[src] = 0;


	
	for (int count = 0; count < V - 1; count++) {
		// Pick the minimum distance vertex from the set of
		// vertices not yet processed. u is always equal to
		// src in the first iteration.
		int u = minDistance(dist, sptSet);		// Find shortest path for all vertices in unexplored ||its now source

		// Mark the picked vertex as processed
		sptSet[u] = true;		//source is being processed

		//finding destinations(all connected edges in unexplored) and upadating all unexplored respectively 
		for (int v = 0; v < V; v++)	//v=destination

			// !sptSet[v]  						Neighbor hasn't been processed,
			// graph[u][v]						An edge exists between u and v
			// dist[u] != INT_MAX				Current vertex is reachable
			// dist[u] + graph[u][v] < dist[v]	New path is shorter
			if (!sptSet[v] 
				&& graph[u][v]
				&& dist[u] != INT_MAX
				&& dist[u] + graph[u][v] < dist[v])

					dist[v] = dist[u] + graph[u][v];	//updating unexplored distances
	}

	// print the constructed distance array
	printSolution(dist);
}

// driver's code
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


