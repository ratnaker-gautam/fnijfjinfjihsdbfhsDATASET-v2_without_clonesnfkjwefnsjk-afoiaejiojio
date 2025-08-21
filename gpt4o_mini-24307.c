//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_CONNECTIONS 10

typedef struct {
    char name[30];
    char ip_address[16];
    int connections[MAX_CONNECTIONS];
    int connection_count;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int node_count;
} Network;

void init_network(Network *network) {
    network->node_count = 0;
}

int add_node(Network *network, const char *name, const char *ip_address) {
    if (network->node_count >= MAX_NODES) {
        printf("Maximum number of nodes reached.\n");
        return -1;
    }
    
    Node *new_node = &network->nodes[network->node_count];
    strncpy(new_node->name, name, sizeof(new_node->name) - 1);
    strncpy(new_node->ip_address, ip_address, sizeof(new_node->ip_address) - 1);
    new_node->connection_count = 0;
    
    network->node_count++;
    return network->node_count - 1;
}

int connect_nodes(Network *network, int node1_index, int node2_index) {
    if (node1_index < 0 || node1_index >= network->node_count || 
        node2_index < 0 || node2_index >= network->node_count) {
        printf("Invalid node index.\n");
        return -1;
    }

    Node *node1 = &network->nodes[node1_index];
    Node *node2 = &network->nodes[node2_index];

    if (node1->connection_count >= MAX_CONNECTIONS || node2->connection_count >= MAX_CONNECTIONS) {
        printf("One of the nodes has reached maximum connections.\n");
        return -1;
    }

    node1->connections[node1->connection_count++] = node2_index;
    node2->connections[node2->connection_count++] = node1_index; // Bi-directional connection
    return 0;
}

void print_network(const Network *network) {
    printf("Network Topology:\n");
    for (int i = 0; i < network->node_count; i++) {
        const Node *node = &network->nodes[i];
        printf("Node: %s (IP: %s)\n", node->name, node->ip_address);
        printf("  Connections: ");
        for (int j = 0; j < node->connection_count; j++) {
            printf("%s ", network->nodes[node->connections[j]].name);
        }
        printf("\n");
    }
}

int main() {
    Network network;
    init_network(&network);

    add_node(&network, "Router", "192.168.1.1");
    add_node(&network, "Switch1", "192.168.1.2");
    add_node(&network, "PC1", "192.168.1.10");
    add_node(&network, "PC2", "192.168.1.11");
    add_node(&network, "Server", "192.168.1.20");

    connect_nodes(&network, 0, 1); // Router - Switch1
    connect_nodes(&network, 1, 2); // Switch1 - PC1
    connect_nodes(&network, 1, 3); // Switch1 - PC2
    connect_nodes(&network, 1, 4); // Switch1 - Server

    print_network(&network);

    return 0;
}