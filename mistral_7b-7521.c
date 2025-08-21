//MISTRAL-7B DATASET v1.0 Category: Network Topology Mapper ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define NUM_NODES 3

typedef struct Node {
    int id;
    int connected_nodes[NUM_NODES];
    int num_connections;
} Node;

void print_nodes(Node nodes[]) {
    for (int i = 0; i < NUM_NODES; ++i) {
        printf("Node %d: Connected to %d\n", nodes[i].id, nodes[i].num_connections);
        for (int j = 0; j < nodes[i].num_connections; ++j) {
            printf("%d ", nodes[i].connected_nodes[j]);
        }
        printf("\n");
    }
}

void create_adjacency_matrix(Node nodes[]) {
    int weight_matrix[NUM_NODES][NUM_NODES] = {0};

    // Set connections and weights
    weight_matrix[0][1] = 1;
    weight_matrix[0][2] = 1;

    nodes[0].connected_nodes[0] = 1;
    nodes[0].connected_nodes[1] = 2;
    nodes[0].num_connections = 2;

    weight_matrix[1][0] = 1;
    nodes[1].connected_nodes[0] = 0;
    nodes[1].num_connections = 1;

    nodes[2].connected_nodes[1] = 0;
    nodes[2].connected_nodes[2] = 2;
    nodes[2].num_connections = 2;

    // Print the adjacency matrix
    for (int i = 0; i < NUM_NODES; ++i) {
        for (int j = 0; j < NUM_NODES; ++j) {
            printf("%d ", weight_matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Node nodes[NUM_NODES];

    for (int i = 0; i < NUM_NODES; ++i) {
        nodes[i].id = i + 1;
    }

    create_adjacency_matrix(nodes);
    print_nodes(nodes);

    return 0;
}