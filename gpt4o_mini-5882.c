//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NODES 100
#define MAX_CONNECTIONS 10

typedef struct {
    char name[50];
    int connections[MAX_CONNECTIONS];
    int connection_count;
} Node;

Node network[MAX_NODES];
int node_count = 0;

void addNode(const char* name) {
    if (node_count < MAX_NODES) {
        strncpy(network[node_count].name, name, sizeof(network[node_count].name) - 1);
        network[node_count].name[sizeof(network[node_count].name) - 1] = '\0';
        network[node_count].connection_count = 0;
        node_count++;
    } else {
        printf("Node limit reached!\n");
    }
}

void addConnection(int nodeA, int nodeB) {
    if (nodeA < node_count && nodeB < node_count) {
        if (network[nodeA].connection_count < MAX_CONNECTIONS &&
            network[nodeB].connection_count < MAX_CONNECTIONS) {
            network[nodeA].connections[network[nodeA].connection_count++] = nodeB;
            network[nodeB].connections[network[nodeB].connection_count++] = nodeA;  // bidirectional
        } else {
            printf("Connection limit reached for one of the nodes!\n");
        }
    } else {
        printf("Invalid node index for connection!\n");
    }
}

void printNetwork() {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < node_count; i++) {
        printf("Node: %s\n", network[i].name);
        printf("Connections: ");
        for (int j = 0; j < network[i].connection_count; j++) {
            printf("%s ", network[network[i].connections[j]].name);
        }
        printf("\n\n");
    }
}

void freeNetwork() {
    memset(network, 0, sizeof(network));
    node_count = 0;
}

int main() {
    // Sample network construction
    addNode("Router");
    addNode("Switch1");
    addNode("Switch2");
    addNode("Server1");
    addNode("Server2");

    addConnection(0, 1); // Router <-> Switch1
    addConnection(0, 2); // Router <-> Switch2
    addConnection(1, 3); // Switch1 <-> Server1
    addConnection(1, 4); // Switch1 <-> Server2
    addConnection(2, 3); // Switch2 <-> Server1

    printNetwork();

    // Free network resources before exit
    freeNetwork();

    return 0;
}