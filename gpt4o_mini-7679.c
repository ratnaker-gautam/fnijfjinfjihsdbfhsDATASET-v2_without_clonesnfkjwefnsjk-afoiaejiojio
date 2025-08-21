//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 20
#define MAX_NAME_LEN 30

typedef struct Node {
    int id;
    char name[MAX_NAME_LEN];
    int connections[MAX_NODES];
    int connection_count;
} Node;

typedef struct Network {
    Node nodes[MAX_NODES];
    int node_count;
} Network;

void init_network(Network* network) {
    network->node_count = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        network->nodes[i].id = -1; // Initialize ID to -1 indicating empty node
        network->nodes[i].connection_count = 0;        
    }
}

void add_node(Network* network, const char* name) {
    if (network->node_count >= MAX_NODES) {
        printf("Network full! Cannot add more nodes.\n");
        return;
    }

    Node* new_node = &network->nodes[network->node_count];
    new_node->id = network->node_count;
    strncpy(new_node->name, name, MAX_NAME_LEN - 1);
    new_node->name[MAX_NAME_LEN - 1] = '\0';
    new_node->connection_count = 0;
    network->node_count++;
    
    printf("Added node: %s (ID: %d)\n", new_node->name, new_node->id);
}

void connect_nodes(Network* network, int id1, int id2) {
    if (id1 == id2) {
        printf("Cannot connect a node to itself.\n");
        return;
    }

    if (id1 >= network->node_count || id2 >= network->node_count) {
        printf("Invalid node ID(s).\n");
        return;
    }

    Node* node1 = &network->nodes[id1];
    Node* node2 = &network->nodes[id2];

    // Check if already connected
    for (int i = 0; i < node1->connection_count; i++) {
        if (node1->connections[i] == id2) {
            printf("Nodes %s and %s are already connected.\n", node1->name, node2->name);
            return;
        }
    }

    // Connect the nodes
    node1->connections[node1->connection_count++] = id2;
    node2->connections[node2->connection_count++] = id1;

    printf("Connected node %s (ID: %d) to node %s (ID: %d)\n", node1->name, id1, node2->name, id2);
}

void print_network(const Network* network) {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < network->node_count; i++) {
        const Node* node = &network->nodes[i];
        printf("Node %d (%s):", node->id, node->name);
        for (int j = 0; j < node->connection_count; j++) {
            printf(" -> %s", network->nodes[node->connections[j]].name);
        }
        printf("\n");
    }
}

int main() {
    Network network;
    init_network(&network);

    add_node(&network, "Router");
    add_node(&network, "Switch");
    add_node(&network, "Workstation 1");
    add_node(&network, "Workstation 2");
    
    connect_nodes(&network, 0, 1); // Router <-> Switch
    connect_nodes(&network, 1, 2); // Switch <-> Workstation 1
    connect_nodes(&network, 1, 3); // Switch <-> Workstation 2
    
    print_network(&network);

    return 0;
}