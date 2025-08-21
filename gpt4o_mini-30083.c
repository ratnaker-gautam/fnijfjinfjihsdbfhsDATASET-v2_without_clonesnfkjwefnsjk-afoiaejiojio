//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int edges[MAX_NODES];
    int edgeCount;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int nodeCount;
} Network;

void initNetwork(Network* network) {
    network->nodeCount = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        network->nodes[i].edgeCount = 0;
        memset(network->nodes[i].name, 0, sizeof(network->nodes[i].name));
        memset(network->nodes[i].edges, 0, sizeof(network->nodes[i].edges));
    }
}

int addNode(Network* network, const char* name) {
    if (network->nodeCount >= MAX_NODES) {
        printf("Network is full! Cannot add node.\n");
        return -1;
    }
    strncpy(network->nodes[network->nodeCount].name, name, MAX_NAME_LEN);
    network->nodeCount++;
    return network->nodeCount - 1; // Return the index of the node
}

void addEdge(Network* network, int from, int to) {
    if (from < 0 || from >= network->nodeCount || to < 0 || to >= network->nodeCount) {
        printf("Invalid node index for edge.\n");
        return;
    }
    network->nodes[from].edges[network->nodes[from].edgeCount++] = to;
    // If the network is undirected, add the edge in reverse too
    network->nodes[to].edges[network->nodes[to].edgeCount++] = from;
}

void printNetwork(const Network* network) {
    printf("Network Topology:\n");
    for (int i = 0; i < network->nodeCount; i++) {
        printf("Node %d (%s):", i, network->nodes[i].name);
        for (int j = 0; j < network->nodes[i].edgeCount; j++) {
            printf(" -> %s", network->nodes[network->nodes[i].edges[j]].name);
        }
        printf("\n");
    }
}

void freeNetwork(Network* network) {
    // In this case, there's nothing to free since all memory is statically allocated
    // But we keep it for modularity and future needs
    network->nodeCount = 0;
}

int main() {
    Network network;
    initNetwork(&network);

    printf("Adding nodes...\n");
    addNode(&network, "Router");
    addNode(&network, "Switch 1");
    addNode(&network, "Switch 2");
    addNode(&network, "Server A");
    addNode(&network, "Server B");

    printf("Adding edges...\n");
    addEdge(&network, 0, 1);  // Router <-> Switch 1
    addEdge(&network, 0, 2);  // Router <-> Switch 2
    addEdge(&network, 1, 3);  // Switch 1 <-> Server A
    addEdge(&network, 1, 4);  // Switch 1 <-> Server B
    addEdge(&network, 2, 3);  // Switch 2 <-> Server A

    printNetwork(&network);

    freeNetwork(&network);
    return 0;
}