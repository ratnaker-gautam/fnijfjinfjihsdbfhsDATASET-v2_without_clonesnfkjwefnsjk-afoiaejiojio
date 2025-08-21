//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_CONNECTIONS 10

typedef struct {
    char name[50];
    int connections[MAX_CONNECTIONS];
    int connection_count;
} Node;

Node nodes[MAX_NODES];
int node_count = 0;

void addNode(const char *name) {
    if (node_count >= MAX_NODES) {
        printf("Maximum nodes limit reached.\n");
        return;
    }
    strcpy(nodes[node_count].name, name);
    nodes[node_count].connection_count = 0;
    node_count++;
}

void addConnection(const char *node1, const char *node2) {
    int idx1 = -1, idx2 = -1;

    for (int i = 0; i < node_count; i++) {
        if (strcmp(nodes[i].name, node1) == 0) idx1 = i;
        if (strcmp(nodes[i].name, node2) == 0) idx2 = i;
    }

    if (idx1 == -1 || idx2 == -1) {
        printf("Node(s) not found.\n");
        return;
    }

    if (nodes[idx1].connection_count >= MAX_CONNECTIONS || nodes[idx2].connection_count >= MAX_CONNECTIONS) {
        printf("Cannot add more connections to the node(s).\n");
        return;
    }

    nodes[idx1].connections[nodes[idx1].connection_count++] = idx2;
    nodes[idx2].connections[nodes[idx2].connection_count++] = idx1;

    printf("Connection established between %s and %s.\n", node1, node2);
}

void displayTopology() {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < node_count; i++) {
        printf("Node: %s\n", nodes[i].name);
        printf("Connections: ");
        for (int j = 0; j < nodes[i].connection_count; j++) {
            printf("%s ", nodes[nodes[i].connections[j]].name);
        }
        printf("\n");
    }
}

void removeConnection(const char *node1, const char *node2) {
    int idx1 = -1, idx2 = -1;

    for (int i = 0; i < node_count; i++) {
        if (strcmp(nodes[i].name, node1) == 0) idx1 = i;
        if (strcmp(nodes[i].name, node2) == 0) idx2 = i;
    }

    if (idx1 == -1 || idx2 == -1) {
        printf("Node(s) not found.\n");
        return;
    }

    for (int j = 0; j < nodes[idx1].connection_count; j++) {
        if (nodes[idx1].connections[j] == idx2) {
            nodes[idx1].connections[j] = nodes[idx1].connections[nodes[idx1].connection_count - 1];
            nodes[idx1].connection_count--;
            break;
        }
    }

    for (int j = 0; j < nodes[idx2].connection_count; j++) {
        if (nodes[idx2].connections[j] == idx1) {
            nodes[idx2].connections[j] = nodes[idx2].connections[nodes[idx2].connection_count - 1];
            nodes[idx2].connection_count--;
            break;
        }
    }

    printf("Connection removed between %s and %s.\n", node1, node2);
}

int main() {
    addNode("Router1");
    addNode("Switch1");
    addNode("PC1");
    addNode("PC2");
    addNode("Server1");

    addConnection("Router1", "Switch1");
    addConnection("Switch1", "PC1");
    addConnection("Switch1", "PC2");
    addConnection("Router1", "Server1");

    displayTopology();

    removeConnection("Switch1", "PC1");
    displayTopology();

    return 0;
}