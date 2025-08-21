//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_NODES 100
#define INF INT_MAX

// Struct to represent a node in the graph
struct Node {
    int id;
    int x;
    int y;
};

// Struct to represent an edge in the graph
struct Edge {
    int src;
    int dest;
    int weight;
};

// Function to add an edge to the graph
void addEdge(struct Edge edges[], int u, int v, int w) {
    edges[u].src = u;
    edges[u].dest = v;
    edges[u].weight = w;
}

// Function to get the minimum distance vertex from the set of vertices not yet included in shortest path tree
int minDistance(int dist[], int sptSet[]) {
    int min = INF, min_index;

    for (int v = 0; v < MAX_NODES; v++)
        if (sptSet[v] == 0 && dist[v] <= min)
            min = dist[v], min_index = v;

    return min_index;
}

// Function to implement Dijkstra's shortest path algorithm
void dijkstra(struct Node nodes[], struct Edge edges[], int n, int start) {
    int dist[MAX_NODES]; // The output array. dist[i] will hold the shortest distance from src to i

    int sptSet[MAX_NODES]; // sptSet[i] will be true if vertex i is included in shortest path tree or shortest distance from src to i is finalized

    // Initialize all distances as INF and stpSet[] as false
    for (int i = 0; i < MAX_NODES; i++)
        dist[i] = INF, sptSet[i] = 0;

    // Distance of source vertex from itself is always 0
    dist[start] = 0;

    // Find shortest path for all vertices
    for (int count = 0; count < n - 1; count++) {
        // Pick the minimum distance vertex from the set of vertices not yet processed
        int u = minDistance(dist, sptSet);

        // Mark the picked vertex as processed
        sptSet[u] = 1;

        // Update dist value of the adjacent vertices of the picked vertex, if it is not in sptSet
        for (int v = 0; v < MAX_NODES; v++)

            if (!sptSet[v] && edges[u].dest == v && dist[u]!= INF && dist[u] + edges[u].weight < dist[v])
                dist[v] = dist[u] + edges[u].weight;
    }

    // Print the constructed distance array
    printf("Vertex \t Distance from Source\n");
    for (int i = 0; i < MAX_NODES; i++)
        printf("%d \t %d\n", i, dist[i]);
}

// Driver program to test above functions
int main() {
    struct Node nodes[] = {{0, 0, "A"}, {1, 2, "B"}, {2, 1, "C"}, {2, 3, "D"}, {3, 1, "E"}};
    struct Edge edges[] = {{0, 1, 4}, {0, 2, 8}, {1, 2, 8}, {1, 3, 7}, {2, 3, 9}, {2, 4, 2}};

    int start = 0; // Starting vertex

    dijkstra(nodes, edges, 5, start);

    return 0;
}