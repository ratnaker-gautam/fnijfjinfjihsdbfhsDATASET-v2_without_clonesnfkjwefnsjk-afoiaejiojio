//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 50
#define MAX_NAME_LENGTH 30

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node *connections[MAX_NODES];
    int connection_count;
} Node;

void initializeNode(Node *node, const char *name) {
    strcpy(node->name, name);
    node->connection_count = 0;
}

void connectNodes(Node *node1, Node *node2) {
    if (node1->connection_count < MAX_NODES && node2->connection_count < MAX_NODES) {
        node1->connections[node1->connection_count++] = node2;
        node2->connections[node2->connection_count++] = node1;  // Assuming bidirectional connection
    } else {
        printf("Connection limit reached for one of the nodes: %s or %s\n", node1->name, node2->name);
    }
}

void printTopology(Node nodes[], int node_count) {
    printf("=== Network Topology ===\n");
    for (int i = 0; i < node_count; i++) {
        printf("Node: %s -> Connected to: ", nodes[i].name);
        for (int j = 0; j < nodes[i].connection_count; j++) {
            printf("%s ", nodes[i].connections[j]->name);
        }
        printf("\n");
    }
    printf("========================\n");
}

void freeNodes(Node nodes[], int node_count) {
    // No dynamic memory allocation in this case, but if we had, we need to free here
    // Leaving this function for future expansion if needed.
}

int main() {
    Node nodes[MAX_NODES];
    int node_count = 0;

    // Initializing network nodes
    initializeNode(&nodes[node_count++], "Router_1");
    initializeNode(&nodes[node_count++], "Switch_1");
    initializeNode(&nodes[node_count++], "PC_1");
    initializeNode(&nodes[node_count++], "PC_2");
    initializeNode(&nodes[node_count++], "Server_1");

    // Connect the nodes
    connectNodes(&nodes[0], &nodes[1]);  // Router_1 to Switch_1
    connectNodes(&nodes[1], &nodes[2]);  // Switch_1 to PC_1
    connectNodes(&nodes[1], &nodes[3]);  // Switch_1 to PC_2
    connectNodes(&nodes[1], &nodes[4]);  // Switch_1 to Server_1

    // Print the current topology
    printTopology(nodes, node_count);

    // Clean up any dynamic memory if allocated (Not applicable here)
    // freeNodes(nodes, node_count);

    return 0;
}