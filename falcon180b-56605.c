//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define INF 9999999
#define V 11

// Number of vertices in the graph
int num_vertices = V;

// Number of edges in the graph
int num_edges = 0;

// Array to hold the graph
int graph[N][N];

// Function to initialize the graph
void init_graph() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            graph[i][j] = INF;
        }
    }
}

// Function to add an edge to the graph
void add_edge(int u, int v, int weight) {
    graph[u][v] = weight;
    graph[v][u] = weight;
    num_edges++;
}

// Function to perform Dijkstra's algorithm
void dijkstra(int start) {
    int i, j, u, v;
    int dist[N];
    int visited[N];

    // Initialize distances and visited array
    for (i = 0; i < N; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }

    // Set the distance of the starting vertex to 0
    dist[start] = 0;

    // Perform Dijkstra's algorithm
    for (i = 0; i < N - 1; i++) {
        int min_dist = INF;
        int u = -1;

        // Find the vertex with the smallest distance
        for (j = 0; j < N; j++) {
            if (!visited[j] && dist[j] <= min_dist) {
                min_dist = dist[j];
                u = j;
            }
        }

        // Mark the vertex as visited
        visited[u] = 1;

        // Update the distances of neighboring vertices
        for (j = 0; j < N; j++) {
            if (graph[u][j]!= INF &&!visited[j]) {
                int new_dist = dist[u] + graph[u][j];

                if (new_dist < dist[j]) {
                    dist[j] = new_dist;
                }
            }
        }
    }

    // Print the shortest distances
    printf("Vertex\tDistance\n");
    for (i = 0; i < N; i++) {
        printf("%d\t%d\n", i, dist[i]);
    }
}

// Main function
int main() {
    int i, j;

    // Initialize the graph
    init_graph();

    // Add edges to the graph
    add_edge(0, 1, 4);
    add_edge(0, 7, 8);
    add_edge(1, 2, 8);
    add_edge(1, 7, 11);
    add_edge(2, 3, 7);
    add_edge(2, 5, 4);
    add_edge(2, 8, 2);
    add_edge(3, 4, 9);
    add_edge(3, 5, 14);
    add_edge(4, 5, 10);
    add_edge(5, 6, 2);
    add_edge(6, 7, 1);
    add_edge(6, 8, 6);
    add_edge(7, 8, 7);

    // Perform Dijkstra's algorithm starting from vertex 0
    dijkstra(0);

    return 0;
}