//Falcon2-11B DATASET v1.0 Category: Graph representation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of nodes in the graph
#define MAX_NODES 100

// Define the maximum number of edges from a node
#define MAX_EDGES 10

// Define the structure for a node
typedef struct node_s {
    int id;
    int num_edges;
    int* edges;
} node_t;

// Function to add an edge to a node
void add_edge(node_t* node, int neighbor_id, int weight) {
    node->edges[node->num_edges] = neighbor_id;
    node->num_edges++;
}

// Function to print the graph representation
void print_graph(node_t* nodes, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: ", i);
        for (int j = 0; j < nodes[i].num_edges; j++) {
            printf("%d (%d) ", nodes[i].edges[j], nodes[i].edges[j] < MAX_EDGES? nodes[i].edges[j] + 1 : nodes[i].edges[j]);
        }
        printf("\n");
    }
}

int main() {
    // Create an array of nodes
    node_t nodes[MAX_NODES];

    // Create the nodes
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        nodes[i].num_edges = 0;
        nodes[i].edges = (int*)malloc(MAX_EDGES * sizeof(int));
    }

    // Add some edges
    add_edge(&nodes[0], 1, 5);
    add_edge(&nodes[0], 2, 3);
    add_edge(&nodes[1], 0, 4);
    add_edge(&nodes[2], 0, 2);
    add_edge(&nodes[2], 1, 1);

    // Print the graph representation
    print_graph(nodes, 3);

    // Free the allocated memory
    for (int i = 0; i < MAX_NODES; i++) {
        free(nodes[i].edges);
    }

    return 0;
}