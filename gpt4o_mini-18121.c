//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int connectedNodes[MAX_NODES];
    int connectionCount;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int nodeCount;
} Network;

void initializeNetwork(Network *network) {
    network->nodeCount = 0;
}

int addNode(Network *network, const char *name) {
    if (network->nodeCount >= MAX_NODES) {
        printf("Network full! Cannot add more nodes.\n");
        return -1;
    }
    strncpy(network->nodes[network->nodeCount].name, name, MAX_NAME_LENGTH);
    network->nodes[network->nodeCount].connectionCount = 0;
    network->nodeCount++;
    return network->nodeCount - 1; // return the index of the new node
}

int connectNodes(Network *network, int nodeIndex1, int nodeIndex2) {
    if (nodeIndex1 >= network->nodeCount || nodeIndex2 >= network->nodeCount) {
        printf("Invalid node index!\n");
        return -1;
    }
    if (nodeIndex1 == nodeIndex2) {
        printf("A node cannot connect to itself!\n");
        return -1;
    }
    network->nodes[nodeIndex1].connectedNodes[network->nodes[nodeIndex1].connectionCount++] = nodeIndex2;
    network->nodes[nodeIndex2].connectedNodes[network->nodes[nodeIndex2].connectionCount++] = nodeIndex1;
    return 0; // connection successful
}

void displayNetwork(const Network *network) {
    for (int i = 0; i < network->nodeCount; i++) {
        printf("Node %d (%s): ", i, network->nodes[i].name);
        for (int j = 0; j < network->nodes[i].connectionCount; j++) {
            printf("%s ", network->nodes[network->nodes[i].connectedNodes[j]].name);
        }
        printf("\n");
    }
}

void freeNetwork(Network *network) {
    // In this case, there is no dynamic memory to free, but this is a placeholder.
    // Could be useful if nodes were allocated dynamically in the future.
}

int main() {
    Network network;
    initializeNetwork(&network);

    int node1 = addNode(&network, "Router 1");
    int node2 = addNode(&network, "Switch 1");
    int node3 = addNode(&network, "Server 1");
    int node4 = addNode(&network, "Router 2");

    connectNodes(&network, node1, node2);
    connectNodes(&network, node2, node3);
    connectNodes(&network, node1, node4);
    connectNodes(&network, node3, node4);

    printf("Network Topology:\n");
    displayNetwork(&network);

    freeNetwork(&network);
    return 0;
}