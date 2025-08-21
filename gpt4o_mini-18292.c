//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define the maximum number of nodes
#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

// Structure to hold node information
typedef struct Node {
    char name[MAX_NAME_LENGTH];
    int id;
    int connections[MAX_NODES];
    int connection_count;
} Node;

// Network topology structure
typedef struct NetworkTopology {
    Node nodes[MAX_NODES];
    int node_count;
} NetworkTopology;

// Function prototypes
void init_network(NetworkTopology *network);
void add_node(NetworkTopology *network, const char *name);
void connect_nodes(NetworkTopology *network, int id1, int id2);
void display_network(const NetworkTopology *network);
void free_network(NetworkTopology *network);

int main() {
    NetworkTopology network;
    init_network(&network);

    add_node(&network, "Router1");
    add_node(&network, "Switch1");
    add_node(&network, "PC1");
    add_node(&network, "PC2");
    
    connect_nodes(&network, 0, 1); // Router1 <-> Switch1
    connect_nodes(&network, 1, 2); // Switch1 <-> PC1
    connect_nodes(&network, 1, 3); // Switch1 <-> PC2

    display_network(&network);
    free_network(&network);
    return 0;
}

void init_network(NetworkTopology *network) {
    network->node_count = 0;
}

void add_node(NetworkTopology *network, const char *name) {
    if (network->node_count < MAX_NODES) {
        Node *new_node = &network->nodes[network->node_count];
        strncpy(new_node->name, name, MAX_NAME_LENGTH);
        new_node->id = network->node_count;
        new_node->connection_count = 0;
        network->node_count++;
    } else {
        printf("Maximum node limit reached!\n");
    }
}

void connect_nodes(NetworkTopology *network, int id1, int id2) {
    if (id1 < network->node_count && id2 < network->node_count) {
        Node *node1 = &network->nodes[id1];
        Node *node2 = &network->nodes[id2];

        if (node1->connection_count < MAX_NODES && node2->connection_count < MAX_NODES) {
            node1->connections[node1->connection_count++] = id2;
            node2->connections[node2->connection_count++] = id1;
        } else {
            printf("Connection limit for one of the nodes reached!\n");
        }
    } else {
        printf("Invalid node IDs for connection!\n");
    }
}

void display_network(const NetworkTopology *network) {
    printf("Network Topology:\n");
    for (int i = 0; i < network->node_count; i++) {
        printf("Node ID: %d, Name: %s, Connected to: ", network->nodes[i].id, network->nodes[i].name);
        for (int j = 0; j < network->nodes[i].connection_count; j++) {
            printf("%d ", network->nodes[i].connections[j]);
        }
        printf("\n");
    }
}

void free_network(NetworkTopology *network) {
    // Since we're using static arrays, we don't need to free any dynamic memory
    printf("Network resources freed.\n");
}