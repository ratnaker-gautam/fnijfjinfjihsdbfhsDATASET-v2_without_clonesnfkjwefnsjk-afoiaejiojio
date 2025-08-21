//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of nodes
#define MAX_NODES 100

// Define the structure of a node
typedef struct {
    char name[10];
    int connections[MAX_NODES];
    int num_connections;
} Node;

// Function to initialize a node with a given name
void init_node(Node* node, char* name) {
    strcpy(node->name, name);
    node->num_connections = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        node->connections[i] = -1;
    }
}

// Function to add a connection between two nodes
void add_connection(Node* node1, Node* node2) {
    for (int i = 0; i < node1->num_connections; i++) {
        if (node1->connections[i] == -1) {
            node1->connections[i] = node2->num_connections;
            node2->connections[node2->num_connections] = i;
            node1->num_connections++;
            node2->num_connections++;
            return;
        }
    }
}

// Function to print the topology map
void print_map(Node* node, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        printf("%s: ", node[i].name);
        for (int j = 0; j < node[i].num_connections; j++) {
            printf("%d ", node[i].connections[j]);
        }
        printf("\n");
    }
}

// Function to main function
int main() {
    // Initialize the nodes
    Node nodes[MAX_NODES];
    for (int i = 0; i < MAX_NODES; i++) {
        init_node(&nodes[i], "Node ");
    }

    // Add connections between nodes
    add_connection(&nodes[0], &nodes[1]);
    add_connection(&nodes[0], &nodes[2]);
    add_connection(&nodes[1], &nodes[3]);
    add_connection(&nodes[2], &nodes[4]);

    // Print the topology map
    int num_nodes = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        if (nodes[i].num_connections > 0) {
            num_nodes++;
        }
    }
    printf("Topology Map:\n");
    print_map(nodes, num_nodes);

    return 0;
}