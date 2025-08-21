//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum number of nodes in the network
#define MAX_NODES 100

// Define structure for a node in the network
typedef struct {
    char name[20];
    int id;
    int connected_nodes[MAX_NODES];
    int num_connections;
} Node;

// Function to initialize a node
void init_node(Node* node, char* name, int id) {
    strcpy(node->name, name);
    node->id = id;
    node->num_connections = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        node->connected_nodes[i] = -1;
    }
}

// Function to connect two nodes
void connect_nodes(Node* node1, Node* node2) {
    int i;
    for (i = 0; i < node1->num_connections; i++) {
        if (node1->connected_nodes[i] == -1) {
            node1->connected_nodes[i] = node2->id;
            node2->connected_nodes[node2->num_connections] = node1->id;
            node2->num_connections++;
            break;
        }
    }
}

// Function to print the network topology
void print_network(Node* nodes, int num_nodes) {
    int i, j;
    for (i = 0; i < num_nodes; i++) {
        printf("Node %s (%d):\n", nodes[i].name, nodes[i].id);
        printf("Connected to:\n");
        for (j = 0; j < nodes[i].num_connections; j++) {
            printf("  Node %s (%d)\n", nodes[(int)nodes[i].connected_nodes[j]].name, nodes[(int)nodes[i].connected_nodes[j]].id);
        }
    }
}

// Main function
int main() {
    Node nodes[MAX_NODES];
    int num_nodes = 0;

    // Initialize nodes
    init_node(&nodes[num_nodes], "Node1", 1);
    num_nodes++;
    init_node(&nodes[num_nodes], "Node2", 2);
    num_nodes++;
    init_node(&nodes[num_nodes], "Node3", 3);
    num_nodes++;

    // Connect nodes
    connect_nodes(&nodes[0], &nodes[1]);
    connect_nodes(&nodes[0], &nodes[2]);
    connect_nodes(&nodes[1], &nodes[2]);

    // Print network topology
    print_network(nodes, num_nodes);

    return 0;
}