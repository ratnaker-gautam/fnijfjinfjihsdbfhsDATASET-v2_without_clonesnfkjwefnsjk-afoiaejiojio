//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of nodes in the network
#define MAX_NODES 100

// Define the structure of a node
typedef struct {
    char name[20];
    int num_connections;
    int connections[10];
} Node;

// Define the structure of the network
typedef struct {
    int num_nodes;
    Node nodes[MAX_NODES];
} Network;

// Function to initialize the network
void init_network(Network *net) {
    net->num_nodes = 0;
}

// Function to add a node to the network
void add_node(Network *net, char *name) {
    Node node;
    strcpy(node.name, name);
    node.num_connections = 0;
    net->nodes[net->num_nodes++] = node;
}

// Function to connect two nodes
void connect_nodes(Network *net, char *node1, char *node2) {
    int i, j;
    for (i = 0; i < net->num_nodes; i++) {
        if (strcmp(net->nodes[i].name, node1) == 0) {
            for (j = 0; j < net->nodes[i].num_connections; j++) {
                if (strcmp(net->nodes[i].connections[j], node2) == 0) {
                    printf("Connection already exists between %s and %s\n", node1, node2);
                    return;
                }
            }
            net->nodes[i].connections[net->nodes[i].num_connections++] = strdup(node2);
            printf("Connection added between %s and %s\n", node1, node2);
            return;
        }
    }
    printf("Node %s not found\n", node1);
}

// Function to display the network topology
void display_topology(Network *net) {
    int i, j;
    for (i = 0; i < net->num_nodes; i++) {
        printf("Node %s:\n", net->nodes[i].name);
        for (j = 0; j < net->nodes[i].num_connections; j++) {
            printf("\t%s\n", net->nodes[i].connections[j]);
        }
    }
}

int main() {
    Network net;
    init_network(&net);
    add_node(&net, "Node1");
    add_node(&net, "Node2");
    add_node(&net, "Node3");
    connect_nodes(&net, "Node1", "Node2");
    connect_nodes(&net, "Node2", "Node3");
    display_topology(&net);
    return 0;
}