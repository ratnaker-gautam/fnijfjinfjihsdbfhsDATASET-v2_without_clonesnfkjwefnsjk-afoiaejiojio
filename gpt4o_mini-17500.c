//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_CONNECTIONS 10

typedef struct {
    char name[50];
    char ip[15];
    char connections[MAX_CONNECTIONS][50];  // array of connected node names
    int connectionCount;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int nodeCount;
} NetworkTopology;

void addNode(NetworkTopology *, const char *, const char *);
void addConnection(NetworkTopology *, const char *, const char *);
void printTopology(const NetworkTopology *);
Node* findNode(NetworkTopology *, const char *);
void displayNode(Node *);

int main() {
    NetworkTopology topology;
    topology.nodeCount = 0;

    // Add nodes
    addNode(&topology, "Router", "192.168.1.1");
    addNode(&topology, "Switch", "192.168.1.2");
    addNode(&topology, "Server1", "192.168.1.10");
    addNode(&topology, "Server2", "192.168.1.11");
    addNode(&topology, "PC1", "192.168.1.100");
    addNode(&topology, "PC2", "192.168.1.101");

    // Add connections
    addConnection(&topology, "Router", "Switch");
    addConnection(&topology, "Switch", "Server1");
    addConnection(&topology, "Switch", "Server2");
    addConnection(&topology, "Switch", "PC1");
    addConnection(&topology, "Switch", "PC2");

    // Print the topology
    printTopology(&topology);

    return 0;
}

void addNode(NetworkTopology *topology, const char *name, const char *ip) {
    if (topology->nodeCount >= MAX_NODES) {
        printf("Maximum node capacity reached!\n");
        return;
    }
    strcpy(topology->nodes[topology->nodeCount].name, name);
    strcpy(topology->nodes[topology->nodeCount].ip, ip);
    topology->nodes[topology->nodeCount].connectionCount = 0;
    topology->nodeCount++;
}

void addConnection(NetworkTopology *topology, const char *node1, const char *node2) {
    Node *n1 = findNode(topology, node1);
    Node *n2 = findNode(topology, node2);
    
    if (n1 == NULL || n2 == NULL) {
        printf("One or both of the nodes not found: %s - %s\n", node1, node2);
        return;
    }

    if (n1->connectionCount >= MAX_CONNECTIONS || n2->connectionCount >= MAX_CONNECTIONS) {
        printf("Connection limit reached for one of the nodes!\n");
        return;
    }

    strcpy(n1->connections[n1->connectionCount], n2->name);
    n1->connectionCount++;

    strcpy(n2->connections[n2->connectionCount], n1->name);
    n2->connectionCount++;
}

Node* findNode(NetworkTopology *topology, const char *name) {
    for (int i = 0; i < topology->nodeCount; i++) {
        if (strcmp(topology->nodes[i].name, name) == 0) {
            return &topology->nodes[i];
        }
    }
    return NULL;
}

void printTopology(const NetworkTopology *topology) {
    printf("Network Topology:\n");
    for (int i = 0; i < topology->nodeCount; i++) {
        displayNode(&topology->nodes[i]);
    }
}

void displayNode(Node *node) {
    printf("Node: %s (IP: %s)\n", node->name, node->ip);
    printf("Connections: ");
    for (int j = 0; j < node->connectionCount; j++) {
        printf("%s ", node->connections[j]);
    }
    printf("\n");
}