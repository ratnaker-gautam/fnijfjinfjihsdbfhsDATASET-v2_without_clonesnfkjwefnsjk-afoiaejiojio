//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: calm
#include <stdio.h>

// Define the maximum number of nodes in the network
#define MAX_NODES 10

// Define the structure of a node
typedef struct node {
    int id;
    int connections[MAX_NODES];
    int num_connections;
} Node;

// Define the structure of the network
typedef struct network {
    Node nodes[MAX_NODES];
    int num_nodes;
} Network;

// Function to initialize the network
void init_network(Network* net) {
    net->num_nodes = 0;
}

// Function to add a node to the network
void add_node(Network* net, int id) {
    if (net->num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }

    Node* node = &net->nodes[net->num_nodes];
    node->id = id;
    node->num_connections = 0;

    net->num_nodes++;
}

// Function to connect two nodes
void connect_nodes(Network* net, int node1_id, int node2_id) {
    Node* node1 = NULL;
    Node* node2 = NULL;

    for (int i = 0; i < net->num_nodes; i++) {
        if (net->nodes[i].id == node1_id) {
            node1 = &net->nodes[i];
        } else if (net->nodes[i].id == node2_id) {
            node2 = &net->nodes[i];
        }
    }

    if (node1 == NULL || node2 == NULL) {
        printf("Error: One or both nodes not found.\n");
        return;
    }

    int num_connections1 = node1->num_connections;
    int num_connections2 = node2->num_connections;

    if (num_connections1 >= MAX_NODES) {
        printf("Error: Node %d has reached maximum number of connections.\n", node1->id);
        return;
    }

    if (num_connections2 >= MAX_NODES) {
        printf("Error: Node %d has reached maximum number of connections.\n", node2->id);
        return;
    }

    node1->connections[num_connections1] = node2_id;
    node2->connections[num_connections2] = node1_id;

    node1->num_connections++;
    node2->num_connections++;
}

// Function to print the network topology
void print_network(Network* net) {
    printf("Network Topology:\n");

    for (int i = 0; i < net->num_nodes; i++) {
        Node* node = &net->nodes[i];

        printf("Node %d:\n", node->id);
        printf("  Connections: ");

        for (int j = 0; j < node->num_connections; j++) {
            printf("%d ", node->connections[j]);
        }

        printf("\n");
    }
}

int main() {
    Network net;
    init_network(&net);

    add_node(&net, 1);
    add_node(&net, 2);
    add_node(&net, 3);

    connect_nodes(&net, 1, 2);
    connect_nodes(&net, 2, 3);

    print_network(&net);

    return 0;
}