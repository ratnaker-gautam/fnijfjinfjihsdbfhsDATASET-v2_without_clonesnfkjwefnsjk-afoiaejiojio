//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of nodes in the network
#define MAX_NODES 100

// Define the structure of each node in the network
typedef struct {
    char name[20];
    int id;
    int num_connections;
    int connections[MAX_NODES];
} Node;

// Function to add a connection between two nodes
void add_connection(Node* node1, int node2_id) {
    for (int i = 0; i < node1->num_connections; i++) {
        if (node1->connections[i] == node2_id) {
            // Connection already exists
            return;
        }
    }
    // Add the new connection
    node1->connections[node1->num_connections++] = node2_id;
}

// Function to print the network topology
void print_topology(Node* nodes, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s\n", i, nodes[i].name);
        printf("Connections: ");
        for (int j = 0; j < nodes[i].num_connections; j++) {
            printf("%d ", nodes[i].connections[j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the nodes array
    Node nodes[MAX_NODES];
    memset(nodes, 0, sizeof(nodes));

    // Add nodes to the network
    nodes[0].id = 0;
    strcpy(nodes[0].name, "Node 1");
    nodes[0].num_connections = 0;

    nodes[1].id = 1;
    strcpy(nodes[1].name, "Node 2");
    nodes[1].num_connections = 0;

    nodes[2].id = 2;
    strcpy(nodes[2].name, "Node 3");
    nodes[2].num_connections = 0;

    // Add connections between the nodes
    add_connection(&nodes[0], 1);
    add_connection(&nodes[0], 2);
    add_connection(&nodes[1], 0);
    add_connection(&nodes[1], 2);

    // Print the network topology
    print_topology(nodes, 3);

    return 0;
}