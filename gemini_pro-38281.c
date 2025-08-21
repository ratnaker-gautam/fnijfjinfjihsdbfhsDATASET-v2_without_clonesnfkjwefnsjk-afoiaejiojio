//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

// Defines the maximum number of nodes in the network
#define MAX_NODES 100

// Defines the maximum length of a node name
#define MAX_NODE_NAME_LENGTH 32

// Defines the maximum number of neighbors a node can have
#define MAX_NEIGHBORS 10

// Structure to represent a node in the network
typedef struct {
    char name[MAX_NODE_NAME_LENGTH];
    int num_neighbors;
    char neighbors[MAX_NEIGHBORS][MAX_NODE_NAME_LENGTH];
} node_t;

// Structure to represent the network
typedef struct {
    int num_nodes;
    node_t nodes[MAX_NODES];
} network_t;

// Function to create a new node
node_t *create_node(char *name) {
    node_t *node = malloc(sizeof(node_t));
    if (node == NULL) {
        return NULL;
    }

    // Copy the name into the node
    strncpy(node->name, name, MAX_NODE_NAME_LENGTH);

    // Initialize the number of neighbors to 0
    node->num_neighbors = 0;

    // Return the node
    return node;
}

// Function to add a neighbor to a node
int add_neighbor(node_t *node, char *neighbor) {
    // Check if the node already has the maximum number of neighbors
    if (node->num_neighbors >= MAX_NEIGHBORS) {
        return -1;
    }

    // Copy the neighbor into the node
    strncpy(node->neighbors[node->num_neighbors], neighbor, MAX_NODE_NAME_LENGTH);

    // Increment the number of neighbors
    node->num_neighbors++;

    // Return 0 to indicate success
    return 0;
}

// Function to create a new network
network_t *create_network() {
    network_t *network = malloc(sizeof(network_t));
    if (network == NULL) {
        return NULL;
    }

    // Initialize the number of nodes to 0
    network->num_nodes = 0;

    // Return the network
    return network;
}

// Function to add a node to a network
int add_node(network_t *network, node_t *node) {
    // Check if the network already has the maximum number of nodes
    if (network->num_nodes >= MAX_NODES) {
        return -1;
    }

    // Copy the node into the network
    network->nodes[network->num_nodes] = *node;

    // Increment the number of nodes
    network->num_nodes++;

    // Return 0 to indicate success
    return 0;
}

// Function to print the network topology
void print_network(network_t *network) {
    for (int i = 0; i < network->num_nodes; i++) {
        printf("Node %s has %d neighbors:\n", network->nodes[i].name, network->nodes[i].num_neighbors);
        for (int j = 0; j < network->nodes[i].num_neighbors; j++) {
            printf("    %s\n", network->nodes[i].neighbors[j]);
        }
    }
}

// Main function
int main() {
    // Create a new network
    network_t *network = create_network();

    // Create some nodes
    node_t *node1 = create_node("Node1");
    node_t *node2 = create_node("Node2");
    node_t *node3 = create_node("Node3");

    // Add the nodes to the network
    add_node(network, node1);
    add_node(network, node2);
    add_node(network, node3);

    // Add some neighbors to the nodes
    add_neighbor(node1, "Node2");
    add_neighbor(node1, "Node3");
    add_neighbor(node2, "Node1");
    add_neighbor(node2, "Node3");
    add_neighbor(node3, "Node1");
    add_neighbor(node3, "Node2");

    // Print the network topology
    print_network(network);

    // Free the memory allocated for the network and nodes
    free(network);
    free(node1);
    free(node2);
    free(node3);

    return 0;
}