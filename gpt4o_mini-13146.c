//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 20
#define MAX_NAME_LENGTH 50

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node* connections[MAX_NODES];
    int connectionCount;
} Node;

typedef struct Kingdom {
    Node nodes[MAX_NODES];
    int nodeCount;
} Kingdom;

void initializeKingdom(Kingdom* kingdom) {
    kingdom->nodeCount = 0;
}

void createNode(Kingdom* kingdom, const char* name) {
    if (kingdom->nodeCount < MAX_NODES) {
        strcpy(kingdom->nodes[kingdom->nodeCount].name, name);
        kingdom->nodes[kingdom->nodeCount].connectionCount = 0;
        kingdom->nodeCount++;
    } else {
        printf("The kingdom has reached its maximum number of nodes!\n");
    }
}

Node* findNode(Kingdom* kingdom, const char* name) {
    for (int i = 0; i < kingdom->nodeCount; i++) {
        if (strcmp(kingdom->nodes[i].name, name) == 0) {
            return &kingdom->nodes[i];
        }
    }
    return NULL;
}

void connectNodes(Kingdom* kingdom, const char* name1, const char* name2) {
    Node* node1 = findNode(kingdom, name1);
    Node* node2 = findNode(kingdom, name2);
    
    if (node1 && node2) {
        if (node1->connectionCount < MAX_NODES && node2->connectionCount < MAX_NODES) {
            node1->connections[node1->connectionCount++] = node2;
            node2->connections[node2->connectionCount++] = node1; // two-way connection
            printf("Connected %s and %s.\n", name1, name2);
        } else {
            printf("One of the nodes cannot have more connections.\n");
        }
    } else {
        printf("One or both of the nodes do not exist!\n");
    }
}

void displayTopology(Kingdom* kingdom) {
    printf("The Kingdom's Connectivity Map:\n");
    for (int i = 0; i < kingdom->nodeCount; i++) {
        Node* node = &kingdom->nodes[i];
        printf("Node: %s is connected to: ", node->name);
        for (int j = 0; j < node->connectionCount; j++) {
            printf("%s ", node->connections[j]->name);
        }
        printf("\n");
    }
}

int main() {
    Kingdom myKingdom;
    initializeKingdom(&myKingdom);
    
    createNode(&myKingdom, "Castle A");
    createNode(&myKingdom, "Castle B");
    createNode(&myKingdom, "Village C");
    createNode(&myKingdom, "Forest D");
    
    connectNodes(&myKingdom, "Castle A", "Castle B");
    connectNodes(&myKingdom, "Castle A", "Village C");
    connectNodes(&myKingdom, "Village C", "Forest D");
    connectNodes(&myKingdom, "Castle B", "Forest D");
    
    displayTopology(&myKingdom);
    
    // Trying to connect the same nodes
    connectNodes(&myKingdom, "Castle A", "Forest D");
    
    // Trying to connect non-existent nodes
    connectNodes(&myKingdom, "Castle E", "Village C");
    
    // Final display of the kingdom's topology
    displayTopology(&myKingdom);
    
    return 0;
}