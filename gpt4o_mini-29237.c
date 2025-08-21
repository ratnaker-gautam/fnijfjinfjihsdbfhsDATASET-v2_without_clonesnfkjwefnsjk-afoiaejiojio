//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node* connections[MAX_NODES];
    int connectionCount;
} Node;

// Function prototypes
Node* createNode(const char* name);
void addConnection(Node* fromNode, Node* toNode);
void printTopology(Node* node, int level);
void freeTopology(Node* node);

int main() {
    Node* nodes[MAX_NODES];
    int nodeCount = 0;
    
    // Create nodes
    nodes[nodeCount++] = createNode("Router");
    nodes[nodeCount++] = createNode("Switch1");
    nodes[nodeCount++] = createNode("Switch2");
    nodes[nodeCount++] = createNode("Server1");
    nodes[nodeCount++] = createNode("Server2");
    nodes[nodeCount++] = createNode("Server3");

    // Define connections
    addConnection(nodes[0], nodes[1]); // Router -> Switch1
    addConnection(nodes[0], nodes[2]); // Router -> Switch2
    addConnection(nodes[1], nodes[3]); // Switch1 -> Server1
    addConnection(nodes[1], nodes[4]); // Switch1 -> Server2
    addConnection(nodes[2], nodes[5]); // Switch2 -> Server3

    // Print the topology
    printf("Network Topology:\n");
    printTopology(nodes[0], 0);

    // Free allocated memory
    for (int i = 0; i < nodeCount; i++) {
        freeTopology(nodes[i]);
    }

    return 0;
}

Node* createNode(const char* name) {
    Node* newNode = malloc(sizeof(Node));
    if (!newNode) {
        fprintf(stderr, "Memory allocation failed for node: %s\n", name);
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->name, name, MAX_NAME_LENGTH);
    newNode->connectionCount = 0;
    return newNode;
}

void addConnection(Node* fromNode, Node* toNode) {
    if (fromNode->connectionCount < MAX_NODES) {
        fromNode->connections[fromNode->connectionCount++] = toNode;
    } else {
        fprintf(stderr, "Max connections reached for node: %s\n", fromNode->name);
    }
}

void printTopology(Node* node, int level) {
    if (node == NULL) return;

    // Print node with indentation based on level
    for (int i = 0; i < level; i++) {
        printf("  ");
    }
    printf("- %s\n", node->name);

    // Print all connections
    for (int i = 0; i < node->connectionCount; i++) {
        printTopology(node->connections[i], level + 1);
    }
}

void freeTopology(Node* node) {
    if (node == NULL) return;

    // Free each connection first
    for (int i = 0; i < node->connectionCount; i++) {
        freeTopology(node->connections[i]);
    }
    free(node);
}