#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define V 5

// Utility function to find the vertex with minimum distance value
int minDistance(int dist[], bool sptSet[]) {
    int min = INT_MAX, min_index;

    for (int v = 0; v < V; v++)
        if (sptSet[v] == false && dist[v] <= min)
            min = dist[v], min_index = v;

    return min_index;
}

// Function that implements Dijkstra's single source shortest path algorithm
void dijkstra(int graph[V][V], int src) {
    int dist[V];     
    bool sptSet[V];  

    // Initialize all distances as INFINITE and stpSet[] as false
    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        sptSet[i] = false;
    }

    // Distance of source vertex from itself is always 0
    dist[src] = 0;

    // Find shortest path for all vertices
    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, sptSet);
        sptSet[u] = true;

        for (int v = 0; v < V; v++)
            if (!sptSet[v] && graph[u][v] && dist[u] != INT_MAX
                && dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
    }

    // Print the constructed distance array
    printf("Vertex \t Distance from Source (0)\n");
    for (int i = 0; i < V; i++)
        printf("%d \t\t %d\n", i, dist[i]);
}

int main() {
    /* Example graph:
       0---1---2
        \  |  /
         \ | /
           3---4
    */
    int graph[V][V] = { 
        { 0, 4, 0, 2, 0 },
        { 4, 0, 3, 1, 0 },
        { 0, 3, 0, 5, 2 },
        { 2, 1, 5, 0, 6 },
        { 0, 0, 2, 6, 0 } 
    };
    
    printf("--- Q1(a) Dijkstra's Shortest Path ---\n");
    dijkstra(graph, 0);

    return 0;
}
