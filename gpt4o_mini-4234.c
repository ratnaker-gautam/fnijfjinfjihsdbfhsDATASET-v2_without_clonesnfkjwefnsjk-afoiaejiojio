//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LEN 50

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
} Node;

typedef struct {
    int from;
    int to;
} Edge;

typedef struct {
    Node nodes[MAX_NODES];
    int nodeCount;
    Edge edges[MAX_NODES * MAX_NODES]; // Assuming a complete graph
    int edgeCount;
} NetworkTopology;

void initializeTopology(NetworkTopology* topo) {
    topo->nodeCount = 0;
    topo->edgeCount = 0;
}

int addNode(NetworkTopology* topo, const char* name) {
    if (topo->nodeCount >= MAX_NODES) {
        printf("Max nodes reached!\n");
        return -1;
    }
    topo->nodes[topo->nodeCount].id = topo->nodeCount;
    strncpy(topo->nodes[topo->nodeCount].name, name, MAX_NAME_LEN);
    topo->nodeCount++;
    return topo->nodeCount - 1;
}

int addEdge(NetworkTopology* topo, int from, int to) {
    if (topo->edgeCount >= MAX_NODES * MAX_NODES) {
        printf("Max edges reached!\n");
        return -1;
    }
    topo->edges[topo->edgeCount].from = from;
    topo->edges[topo->edgeCount].to = to;
    topo->edgeCount++;
    return topo->edgeCount - 1;
}

void displayTopology(const NetworkTopology* topo) {
    printf("Network Topology:\n");
    for (int i = 0; i < topo->nodeCount; i++) {
        printf("Node %d: %s\n", topo->nodes[i].id, topo->nodes[i].name);
    }
    printf("Connections:\n");
    for (int i = 0; i < topo->edgeCount; i++) {
        printf("Edge from %s to %s\n", topo->nodes[topo->edges[i].from].name, topo->nodes[topo->edges[i].to].name);
    }
}

int main() {
    NetworkTopology topo;
    initializeTopology(&topo);

    // Example nodes
    addNode(&topo, "Router1");
    addNode(&topo, "Switch1");
    addNode(&topo, "Server1");
    addNode(&topo, "PC1");

    // Example edges
    addEdge(&topo, 0, 1); // Router1 to Switch1
    addEdge(&topo, 1, 2); // Switch1 to Server1
    addEdge(&topo, 1, 3); // Switch1 to PC1

    displayTopology(&topo);

    // Dynamic Interaction Example
    char inputName[MAX_NAME_LEN];
    while (1) {
        printf("Enter a new node name (or 'exit' to quit): ");
        scanf("%s", inputName);
        if (strcmp(inputName, "exit") == 0) {
            break;
        }
        addNode(&topo, inputName);
        printf("Node added: %s\n", inputName);
        displayTopology(&topo);
    }

    return 0;
}