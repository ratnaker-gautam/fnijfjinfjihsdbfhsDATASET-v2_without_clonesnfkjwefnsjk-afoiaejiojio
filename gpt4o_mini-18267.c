//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    int connections[MAX_NODES];
    int connectionCount;
} Node;

Node nodes[MAX_NODES];
int nodeCount = 0;

void addNode(char *name) {
    if (nodeCount >= MAX_NODES) {
        printf("Maximum node limit reached.\n");
        return;
    }
    strncpy(nodes[nodeCount].name, name, MAX_NAME_LENGTH);
    nodes[nodeCount].connectionCount = 0;
    nodeCount++;
}

void addConnection(int fromIndex, int toIndex) {
    if (fromIndex >= nodeCount || toIndex >= nodeCount) {
        printf("Invalid node index.\n");
        return;
    }
    nodes[fromIndex].connections[nodes[fromIndex].connectionCount++] = toIndex;
    nodes[toIndex].connections[nodes[toIndex].connectionCount++] = fromIndex; // Bidirectional
}

void printNetworkTopology() {
    printf("Network Topology:\n");
    for (int i = 0; i < nodeCount; i++) {
        printf("Node %d: %s\n", i, nodes[i].name);
        printf("Connections: ");
        for (int j = 0; j < nodes[i].connectionCount; j++) {
            printf("%s ", nodes[nodes[i].connections[j]].name);
        }
        printf("\n");
    }
}

int main() {
    addNode("Router1");
    addNode("Switch1");
    addNode("Server1");
    addNode("Workstation1");
    addNode("Workstation2");
    
    addConnection(0, 1); // Router1 <-> Switch1
    addConnection(1, 2); // Switch1 <-> Server1
    addConnection(1, 3); // Switch1 <-> Workstation1
    addConnection(1, 4); // Switch1 <-> Workstation2

    printNetworkTopology();

    return 0;
}