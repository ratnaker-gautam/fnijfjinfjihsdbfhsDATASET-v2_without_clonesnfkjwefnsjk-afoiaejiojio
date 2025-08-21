//MISTRAL-7B DATASET v1.0 Category: Network Topology Mapper ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100
#define MAX_EDGES 10000

typedef struct {
    int from, to, weight;
} Edge;

int main() {
    int num_nodes, num_edges;
    int **adj_matrix;
    Edge edges[MAX_EDGES];

    // Input number of nodes and edges
    printf("Enter the number of nodes: ");
    scanf("%d", &num_nodes);
    printf("Enter the number of edges: ");
    scanf("%d", &num_edges);

    // Allocate memory for adjacency matrix
    adj_matrix = (int **)calloc(num_nodes, sizeof(int *));
    for (int i = 0; i < num_nodes; i++) {
        adj_matrix[i] = (int *)calloc(num_nodes, sizeof(int));
    }

    // Input edges and their weights
    printf("\nEnter edges and their weights (format: from to weight)\n");
    for (int i = 0; i < num_edges; i++) {
        scanf("%d%d%d", &edges[i].from, &edges[i].to, &edges[i].weight);
        adj_matrix[edges[i].from][edges[i].to] = edges[i].weight;
        adj_matrix[edges[i].to][edges[i].from] = edges[i].weight;
    }

    // Print adjacency matrix
    printf("\nAdjacency matrix:\n");
    for (int i = 0; i < num_nodes; i++) {
        for (int j = 0; j < num_nodes; j++) {
            printf("%d ", adj_matrix[i][j]);
        }
        printf("\n");
    }

    // Free memory
    for (int i = 0; i < num_nodes; i++) {
        free(adj_matrix[i]);
    }
    free(adj_matrix);

    return 0;
}