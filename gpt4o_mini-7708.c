//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LEN 50

typedef struct Node {
    char name[MAX_NAME_LEN];
    struct Node *connections[MAX_NODES];
    int connectionCount;
} Node;

Node *nodes[MAX_NODES];
int nodeCount = 0;

Node *createNode(const char *name) {
    if (nodeCount >= MAX_NODES) {
        printf("Maximum number of nodes reached.\n");
        return NULL;
    }
    Node *newNode = (Node *)malloc(sizeof(Node));
    strncpy(newNode->name, name, MAX_NAME_LEN);
    newNode->connectionCount = 0;
    nodes[nodeCount++] = newNode;
    return newNode;
}

void connectNodes(Node *nodeA, Node *nodeB) {
    if (nodeA && nodeB && nodeA->connectionCount < MAX_NODES && nodeB->connectionCount < MAX_NODES) {
        nodeA->connections[nodeA->connectionCount++] = nodeB;
        nodeB->connections[nodeB->connectionCount++] = nodeA; // Assuming bidirectional connection
    } else {
        printf("Connection cannot be established.\n");
    }
}

void displayTopology() {
    printf("Current Network Topology:\n");
    for (int i = 0; i < nodeCount; i++) {
        printf("Node %s is connected to:", nodes[i]->name);
        for (int j = 0; j < nodes[i]->connectionCount; j++) {
            printf(" %s", nodes[i]->connections[j]->name);
        }
        printf("\n");
    }
}

Node *findNodeByName(const char *name) {
    for (int i = 0; i < nodeCount; i++) {
        if (strcmp(nodes[i]->name, name) == 0) {
            return nodes[i];
        }
    }
    return NULL;
}

int main() {
    char command[256];
    printf("Welcome to the Network Topology Mapper!\n");
    printf("Commands:\n");
    printf("1. add <node_name>\n");
    printf("2. connect <nodeA_name> <nodeB_name>\n");
    printf("3. show\n");
    printf("4. exit\n");

    while (1) {
        printf("Enter Command: ");
        fgets(command, sizeof(command), stdin);

        char *token = strtok(command, " \n");
        if (!token) continue;

        if (strcmp(token, "add") == 0) {
            token = strtok(NULL, " \n");
            if (token) {
                createNode(token);
                printf("Node %s added to the network.\n", token);
            } else {
                printf("Please provide a node name.\n");
            }
        } else if (strcmp(token, "connect") == 0) {
            char *nodeA_name = strtok(NULL, " \n");
            char *nodeB_name = strtok(NULL, " \n");
            if (nodeA_name && nodeB_name) {
                Node *nodeA = findNodeByName(nodeA_name);
                Node *nodeB = findNodeByName(nodeB_name);
                if (nodeA && nodeB) {
                    connectNodes(nodeA, nodeB);
                    printf("Connected %s and %s.\n", nodeA_name, nodeB_name);
                } else {
                    printf("One or both nodes not found.\n");
                }
            } else {
                printf("Please provide two node names to connect.\n");
            }
        } else if (strcmp(token, "show") == 0) {
            displayTopology();
        } else if (strcmp(token, "exit") == 0) {
            printf("Exiting Network Topology Mapper. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    // Free allocated nodes
    for (int i = 0; i < nodeCount; i++) {
        free(nodes[i]);
    }
    
    return 0;
}