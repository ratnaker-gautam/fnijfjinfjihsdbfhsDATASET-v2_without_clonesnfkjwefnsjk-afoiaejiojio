//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 50
#define MAX_CONNECTIONS 10

typedef struct {
    char name[50];
    int id;
    int connectionCount;
    int connections[MAX_CONNECTIONS]; // stores ids of connected nodes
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
        printf("Max node limit reached!\n");
        return -1;
    }
    Node *newNode = &network->nodes[network->nodeCount];
    strncpy(newNode->name, name, sizeof(newNode->name) - 1);
    newNode->name[sizeof(newNode->name) - 1] = '\0';
    newNode->id = network->nodeCount;
    newNode->connectionCount = 0;
    network->nodeCount++;
    return newNode->id;
}

int connectNodes(Network *network, int idA, int idB) {
    if (idA >= network->nodeCount || idB >= network->nodeCount) {
        printf("Invalid node id(s)!\n");
        return -1;
    }
    Node *nodeA = &network->nodes[idA];
    Node *nodeB = &network->nodes[idB];

    if (nodeA->connectionCount >= MAX_CONNECTIONS || nodeB->connectionCount >= MAX_CONNECTIONS) {
        printf("Max connection limit reached for one or both nodes!\n");
        return -1;
    }

    nodeA->connections[nodeA->connectionCount++] = idB;
    nodeB->connections[nodeB->connectionCount++] = idA;
    return 0;
}

void printNetwork(const Network *network) {
    printf("Network Topology:\n");
    for (int i = 0; i < network->nodeCount; i++) {
        const Node *node = &network->nodes[i];
        printf("Node ID: %d, Name: %s, Connections: ", node->id, node->name);
        for (int j = 0; j < node->connectionCount; j++) {
            printf("%d ", node->connections[j]);
        }
        printf("\n");
    }
}

void freeNetwork(Network *network) {
    // In this simple case, we don't have dynamic memory to free,
    // but we can reset the nodeCount.
    network->nodeCount = 0;
}

int main() {
    Network network;
    initializeNetwork(&network);

    int nodeA = addNode(&network, "Router");
    int nodeB = addNode(&network, "Switch");
    int nodeC = addNode(&network, "Server");
    int nodeD = addNode(&network, "PC1");
    int nodeE = addNode(&network, "PC2");

    connectNodes(&network, nodeA, nodeB);
    connectNodes(&network, nodeB, nodeC);
    connectNodes(&network, nodeB, nodeD);
    connectNodes(&network, nodeD, nodeE);
    connectNodes(&network, nodeC, nodeE);

    printNetwork(&network);

    freeNetwork(&network);
    return 0;
}