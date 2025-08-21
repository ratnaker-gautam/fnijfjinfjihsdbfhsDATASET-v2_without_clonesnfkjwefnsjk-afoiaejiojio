//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of nodes in the network
#define MAX_NODES 100

// Define the structure of a node
typedef struct {
    char name[20];
    int num_connections;
    int connections[MAX_NODES];
} Node;

// Define the structure of the network
typedef struct {
    Node nodes[MAX_NODES];
    int num_nodes;
} Network;

// Function to add a node to the network
void add_node(Network *net, char *name) {
    // Check if the network is full
    if (net->num_nodes >= MAX_NODES) {
        printf("Error: Network is full.\n");
        return;
    }

    // Add the new node to the network
    net->nodes[net->num_nodes].name[0] = '\0';
    strcpy(net->nodes[net->num_nodes].name, name);
    net->nodes[net->num_nodes].num_connections = 0;
    net->num_nodes++;
}

// Function to connect two nodes in the network
void connect_nodes(Network *net, char *node1, char *node2) {
    // Find the indices of the two nodes
    int node1_index = -1;
    int node2_index = -1;
    for (int i = 0; i < net->num_nodes; i++) {
        if (strcmp(net->nodes[i].name, node1) == 0) {
            node1_index = i;
        } else if (strcmp(net->nodes[i].name, node2) == 0) {
            node2_index = i;
        }
    }

    // Check if the nodes are valid
    if (node1_index == -1 || node2_index == -1) {
        printf("Error: Invalid node name.\n");
        return;
    }

    // Add the connection to both nodes
    net->nodes[node1_index].connections[net->nodes[node1_index].num_connections++] = node2_index;
    net->nodes[node2_index].connections[net->nodes[node2_index].num_connections++] = node1_index;
}

// Function to print the network topology
void print_network(Network *net) {
    // Print the header
    printf("Network Topology:\n");
    printf("--------------------\n");

    // Print the nodes
    for (int i = 0; i < net->num_nodes; i++) {
        printf("%s (%d connections)\n", net->nodes[i].name, net->nodes[i].num_connections);
    }

    // Print the connections
    printf("\nConnections:\n");
    for (int i = 0; i < net->num_nodes; i++) {
        printf("Node %s is connected to:\n", net->nodes[i].name);
        for (int j = 0; j < net->nodes[i].num_connections; j++) {
            printf("%s\n", net->nodes[net->nodes[i].connections[j]].name);
        }
    }
}

// Main function
int main() {
    // Initialize the network
    Network net;
    net.num_nodes = 0;

    // Add nodes to the network
    add_node(&net, "Node 1");
    add_node(&net, "Node 2");
    add_node(&net, "Node 3");

    // Connect the nodes
    connect_nodes(&net, "Node 1", "Node 2");
    connect_nodes(&net, "Node 2", "Node 3");

    // Print the network topology
    print_network(&net);

    return 0;
}