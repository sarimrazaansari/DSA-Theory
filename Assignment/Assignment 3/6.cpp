#include <iostream>
using namespace std;

const int V = 8;
const int INF = 1000000;
int g[V][V];

struct Edge
{
    int u;
    int v;
    int w;
};

void addEdge(int u, int v, int w)
{
    g[u][v] = w;
    g[v][u] = w;
}

void printDist(int* d)
{
    for (int i = 1; i < V; i++)
    {
        if (d[i] >= INF) cout << "INF\t";
        else cout << d[i] << "\t";
    }
    cout << "\n";
}

void dijkstra(int src, int dest)
{
    int dist[V];
    int pred[V];
    bool vis[V];
    for (int i = 0; i < V; i++)
    {
        dist[i] = INF;
        pred[i] = 0;
        vis[i] = false;
    }
    dist[src] = 0;
    cout << "Iter\tPick\td1\td2\td3\td4\td5\td6\td7\n";
    cout << "Init\t-\t";
    printDist(dist);
    for (int it = 1; it < V; it++)
    {
        int u = -1;
        for (int i = 1; i < V; i++)
            if (!vis[i] && dist[i] < INF && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1) break;
        vis[u] = true;
        for (int v = 1; v < V; v++)
        {
            if (g[u][v] > 0 && !vis[v] && dist[u] + g[u][v] < dist[v])
            {
                dist[v] = dist[u] + g[u][v];
                pred[v] = u;
                cout << "  update: d" << v << " = " << dist[v] << ", predecessor = " << u << "\n";
            }
        }
        cout << it << "\t" << u << "\t";
        printDist(dist);
    }
    cout << "\nVertex\tDistance\tPredecessor\n";
    for (int i = 1; i < V; i++)
    {
        cout << i << "\t" << dist[i] << "\t\t";
        if (pred[i] == 0) cout << "-\n";
        else cout << pred[i] << "\n";
    }
    int path[V];
    int len = 0;
    for (int c = dest; c != 0; c = pred[c]) path[len++] = c;
    cout << "Shortest path from " << src << " to " << dest << ": ";
    for (int i = len - 1; i >= 0; i--)
    {
        cout << path[i];
        if (i > 0) cout << " -> ";
    }
    cout << "\nDistance: " << dist[dest] << "\n";
}

void prim(int start)
{
    int key[V];
    int parent[V];
    bool in[V];
    for (int i = 0; i < V; i++)
    {
        key[i] = INF;
        parent[i] = 0;
        in[i] = false;
    }
    key[start] = 0;
    int total = 0;
    for (int step = 1; step < V; step++)
    {
        int u = -1;
        for (int i = 1; i < V; i++)
            if (!in[i] && key[i] < INF && (u == -1 || key[i] < key[u])) u = i;
        in[u] = true;
        if (parent[u] == 0)
        {
            cout << "Step " << step << ": start at vertex " << u << "\n";
        }
        else
        {
            cout << "Step " << step << ": select edge " << parent[u] << "-" << u << " (weight " << key[u] << ")\n";
            total += key[u];
        }
        for (int v = 1; v < V; v++)
        {
            if (g[u][v] > 0 && !in[v] && g[u][v] < key[v])
            {
                key[v] = g[u][v];
                parent[v] = u;
            }
        }
    }
    cout << "Total MST cost (Prim): " << total << "\n";
}

int findSet(int* p, int x)
{
    while (p[x] != x)
    {
        p[x] = p[p[x]];
        x = p[x];
    }
    return x;
}

void kruskal()
{
    Edge e[12] = {{1, 2, 2}, {1, 3, 4}, {1, 4, 1}, {2, 4, 3}, {2, 5, 10}, {3, 4, 2},
                  {3, 6, 5}, {4, 5, 7}, {4, 6, 8}, {4, 7, 4}, {5, 7, 6}, {6, 7, 1}};
    for (int i = 1; i < 12; i++)
    {
        Edge key = e[i];
        int j = i - 1;
        while (j >= 0 && e[j].w > key.w)
        {
            e[j + 1] = e[j];
            j--;
        }
        e[j + 1] = key;
    }
    cout << "Edges in ascending order of weight:\n";
    for (int i = 0; i < 12; i++) cout << e[i].u << "-" << e[i].v << " (" << e[i].w << ")\n";
    int p[V];
    for (int i = 0; i < V; i++) p[i] = i;
    int total = 0;
    int chosen = 0;
    cout << "\nProcessing:\n";
    for (int i = 0; i < 12; i++)
    {
        int a = findSet(p, e[i].u);
        int b = findSet(p, e[i].v);
        cout << e[i].u << "-" << e[i].v << " (" << e[i].w << "): ";
        if (a != b)
        {
            p[a] = b;
            total += e[i].w;
            chosen++;
            cout << "selected\n";
        }
        else
        {
            cout << "rejected (cycle)\n";
        }
    }
    cout << "Edges in MST: " << chosen << "\n";
    cout << "Total MST cost (Kruskal): " << total << "\n";
}

int main()
{
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++) g[i][j] = 0;
    addEdge(1, 2, 2);
    addEdge(1, 3, 4);
    addEdge(1, 4, 1);
    addEdge(2, 4, 3);
    addEdge(2, 5, 10);
    addEdge(3, 4, 2);
    addEdge(3, 6, 5);
    addEdge(4, 5, 7);
    addEdge(4, 6, 8);
    addEdge(4, 7, 4);
    addEdge(5, 7, 6);
    addEdge(6, 7, 1);

    cout << "Dijkstra from vertex 1\n";
    dijkstra(1, 7);
    cout << "\nPrim from vertex 1\n";
    prim(1);
    cout << "\nKruskal\n";
    kruskal();
    return 0;
}