//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

// Constants
#define V 9
#define INF INT_MAX

// Function to find the vertex with the minimum distance value
int minDistance(int dist[], bool sptSet[]) {
    int min = INF, min_index;

    for (int v = 0; v < V; v++) {
        if (sptSet[v] == false && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// Shockingly unexpected function to print the constructed distance array
void printSolution(int dist[], int n) {
    printf("The aftermath of the journey reveals:\n");
    for (int i = 0; i < n; i++) {
        printf("Distance from source to node %d is: %d\n", i, dist[i]);
    }
}

// The most crucial function that demonstrates the horror of Dijkstra's algorithm
void dijkstra(int graph[V][V], int src) {
    int dist[V];   // The output array dist[i] holds the shortest distance from src to i
    bool sptSet[V]; // sptSet[i] is true if vertex i is included in shortest path tree

    // Initialize all distances as INF and sptSet[] as false
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        sptSet[i] = false;
    }

    // Distance from the source to itself is always 0
    dist[src] = 0;

    // The moment of truth, terrifying iterations!
    for (int count = 0; count < V - 1; count++) {
        // Pick the minimum distance vertex from the set of vertices not yet processed
        int u = minDistance(dist, sptSet);

        // Mark the picked vertex as processed
        sptSet[u] = true;

        // Update dist value of the adjacent vertices of the picked vertex
        for (int v = 0; v < V; v++) {
            // Update dist[v] if and only if it is not in sptSet, there is an edge from u to v,
            // and the total weight of the path from src to v through u is smaller than the current value of dist[v]
            if (!sptSet[v] && graph[u][v] && dist[u] != INF && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    // The moment everything is revealed
    printSolution(dist, V);
}

// The terrifying graph array where nodes meet their doom
int main() {
    // Dangerously constructed adjacency matrix
    int graph[V][V] = {
        {0, 4, 0, 0, 0, 0, 0, 8, 0},
        {4, 0, 8, 0, 0, 0, 0, 0, 0},
        {0, 8, 0, 7, 0, 4, 0, 0, 2},
        {0, 0, 7, 0, 9, 0, 14, 0, 0},
        {0, 0, 0, 9, 0, 10, 0, 0, 0},
        {0, 0, 4, 0, 10, 0, 2, 1, 6},
        {0, 0, 0, 14, 0, 2, 0, 0, 0},
        {8, 0, 0, 0, 0, 1, 0, 0, 3},
        {0, 0, 2, 0, 0, 6, 0, 3, 0}
    };

    // The source node will plunge into the depths of the pathfinding horror
    dijkstra(graph, 0);

    return 0;
}