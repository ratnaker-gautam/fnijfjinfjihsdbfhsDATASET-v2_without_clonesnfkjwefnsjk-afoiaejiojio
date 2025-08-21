//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

// Node struct
typedef struct {
    int vertex;
    int weight;
} Node;

// Adjacency matrix
Node adj_matrix[100][100];

// Function to initialize the adjacency matrix with given weights
void initialize_adjacency_matrix(int num_vertices, int num_edges, int* edge_weights) {
    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            adj_matrix[i][j].vertex = -1; // Default value for unconnected vertices
            adj_matrix[i][j].weight = INT_MAX; // Default weight value
        }
    }

    for (int i = 0; i < num_edges; i++) {
        int src = edge_weights[i*2];
        int dest = edge_weights[i*2+1];
        adj_matrix[src][dest].weight = edge_weights[i*2+2];
        adj_matrix[dest][src].weight = adj_matrix[src][dest].weight;
    }
}

// Function to find the shortest path using Dijkstra's algorithm
int dijkstra(int src, int dest) {
    int num_vertices = 100;
    int num_edges = 0;
    int* edge_weights = (int*)malloc(num_vertices*num_vertices*sizeof(int));

    // Initialize adjacency matrix with given weights
    initialize_adjacency_matrix(num_vertices, num_edges, edge_weights);

    // Set the distance to the source vertex as 0
    adj_matrix[src][src].weight = 0;

    // Set the distance to all other vertices as infinity
    for (int i = 0; i < num_vertices; i++) {
        for (int j = 0; j < num_vertices; j++) {
            adj_matrix[i][j].weight = INT_MAX;
        }
    }

    // Set the distance to the destination vertex as infinity
    adj_matrix[dest][dest].weight = INT_MAX;

    // Set the distance to the source vertex as 0
    adj_matrix[src][src].weight = 0;

    // Create a queue for BFS
    int front = 0;
    int rear = 0;
    bool *visited = (bool*)malloc(num_vertices*sizeof(bool));
    for (int i = 0; i < num_vertices; i++) {
        visited[i] = false;
    }

    int current_vertex = src;
    int current_weight = adj_matrix[src][src].weight;
    int min_weight = current_weight;

    // Perform BFS
    while (rear < front) {
        for (int i = 0; i < num_vertices; i++) {
            if (!visited[i]) {
                visited[i] = true;
                adj_matrix[current_vertex][i].weight = min_weight;
                printf("(%d,%d) %d\n", current_vertex, i, min_weight);
                if (i == dest) {
                    printf("Shortest path from %d to %d: %d\n", src, dest, min_weight);
                    return min_weight;
                }
                rear++;
            }
        }
        current_vertex = adj_matrix[current_vertex][rear-1].vertex;
        min_weight = adj_matrix[current_vertex][rear-1].weight;
        front++;
    }

    // No path exists
    printf("No path exists from %d to %d\n", src, dest);
    return -1;
}

int main() {
    int num_vertices = 4;
    int num_edges = 3;
    int edge_weights[] = {0, 1, 2, 3, 4}; // (src, dest, weight)
    dijkstra(0, 3);
    return 0;
}