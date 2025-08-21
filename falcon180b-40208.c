//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of nodes in the network
#define MAX_NODES 100

// Define the structure for a node
typedef struct {
    int id;
    bool visited;
    int num_neighbors;
    int *neighbors;
} Node;

// Define the function to initialize a node
void init_node(Node *node, int id) {
    node->id = id;
    node->visited = false;
    node->num_neighbors = 0;
    node->neighbors = NULL;
}

// Define the function to add a neighbor to a node
void add_neighbor(Node *node, int neighbor_id) {
    if (node->num_neighbors == MAX_NODES) {
        printf("Error: Maximum number of neighbors reached.\n");
        return;
    }
    node->neighbors = realloc(node->neighbors, sizeof(int) * ++node->num_neighbors);
    node->neighbors[node->num_neighbors - 1] = neighbor_id;
}

// Define the function to print the network topology
void print_network(Node *nodes, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d:\n", nodes[i].id);
        for (int j = 0; j < nodes[i].num_neighbors; j++) {
            printf("  Neighbor %d\n", nodes[i].neighbors[j]);
        }
    }
}

// Define the recursive function to map the network topology
void map_network(Node *nodes, int num_nodes, int start_node_id) {
    // Initialize the starting node
    Node *start_node = &nodes[start_node_id];
    init_node(start_node, start_node_id);

    // Visit the starting node
    start_node->visited = true;

    // Iterate over the neighbors of the starting node
    for (int i = 0; i < start_node->num_neighbors; i++) {
        int neighbor_id = start_node->neighbors[i];

        // Check if the neighbor has already been visited
        Node *neighbor_node = NULL;
        for (int j = 0; j < num_nodes; j++) {
            if (nodes[j].id == neighbor_id) {
                neighbor_node = &nodes[j];
                break;
            }
        }
        if (neighbor_node == NULL || neighbor_node->visited) {
            continue;
        }

        // Recursively map the neighbor's network topology
        map_network(nodes, num_nodes, neighbor_node->id);
    }
}

// Define the main function
int main() {
    // Initialize the network nodes
    Node nodes[MAX_NODES];
    for (int i = 0; i < MAX_NODES; i++) {
        init_node(&nodes[i], i);
    }

    // Add edges between the nodes
    add_neighbor(&nodes[0], 1);
    add_neighbor(&nodes[1], 0);
    add_neighbor(&nodes[1], 2);
    add_neighbor(&nodes[2], 1);
    add_neighbor(&nodes[2], 3);
    add_neighbor(&nodes[3], 2);

    // Print the network topology before mapping
    printf("Network Topology before Mapping:\n");
    print_network(nodes, MAX_NODES);

    // Map the network topology starting from node 0
    map_network(nodes, MAX_NODES, 0);

    // Print the network topology after mapping
    printf("\nNetwork Topology after Mapping:\n");
    print_network(nodes, MAX_NODES);

    return 0;
}