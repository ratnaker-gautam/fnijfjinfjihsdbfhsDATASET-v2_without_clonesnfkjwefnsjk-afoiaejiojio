//GEMINI-pro DATASET v1.0 Category: Educational ; Style: decentralized
/*
 * This program attempts to simulate a simple decentralized system
 * where multiple nodes can interact with each other.
 */

#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of nodes in the system
#define MAX_NODES 10

// Define the maximum number of connections per node
#define MAX_CONNECTIONS 5

// Define the data structure for a node
typedef struct node {
    int id;
    int num_connections;
    int connections[MAX_CONNECTIONS];
} node;

// Initialize the system with the specified number of nodes
void init_system(node *nodes, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        nodes[i].id = i;
        nodes[i].num_connections = 0;
    }
}

// Establish a connection between two nodes
void connect_nodes(node *nodes, int node1, int node2) {
    if (nodes[node1].num_connections < MAX_CONNECTIONS && nodes[node2].num_connections < MAX_CONNECTIONS) {
        nodes[node1].connections[nodes[node1].num_connections++] = node2;
        nodes[node2].connections[nodes[node2].num_connections++] = node1;
    }
}

// Broadcast a message from one node to all its neighbors
void broadcast_message(node *nodes, int node, const char *message) {
    for (int i = 0; i < nodes[node].num_connections; i++) {
        printf("Node %d broadcasting message '%s' to node %d\n",
            nodes[node].id, message, nodes[nodes[node].connections[i]].id);
    }
}

// Simulate the system by having each node broadcast a message
void simulate_system(node *nodes, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        char message[100];
        sprintf(message, "Message from node %d", nodes[i].id);
        broadcast_message(nodes, i, message);
    }
}

// Print the topology of the system
void print_topology(node *nodes, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d is connected to: ", nodes[i].id);
        for (int j = 0; j < nodes[i].num_connections; j++) {
            printf("%d ", nodes[nodes[i].connections[j]].id);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the system with 5 nodes
    node nodes[MAX_NODES];
    init_system(nodes, 5);

    // Establish connections between the nodes
    connect_nodes(nodes, 0, 1);
    connect_nodes(nodes, 0, 2);
    connect_nodes(nodes, 1, 3);
    connect_nodes(nodes, 2, 4);
    connect_nodes(nodes, 3, 4);

    // Print the topology of the system
    print_topology(nodes, 5);

    // Simulate the system by having each node broadcast a message
    simulate_system(nodes, 5);

    return 0;
}