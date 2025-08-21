//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50
#define MAX_CONNECTIONS 10

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node* connections[MAX_CONNECTIONS];
    int connectionCount;
} Node;

Node* createNode(const char* name) {
    Node* newNode = malloc(sizeof(Node));
    strncpy(newNode->name, name, MAX_NAME_LENGTH);
    newNode->connectionCount = 0;
    return newNode;
}

void addConnection(Node* nodeA, Node* nodeB) {
    if (nodeA->connectionCount < MAX_CONNECTIONS && nodeB->connectionCount < MAX_CONNECTIONS) {
        nodeA->connections[nodeA->connectionCount++] = nodeB;
        nodeB->connections[nodeB->connectionCount++] = nodeA; // bidirectional connection
    } else {
        printf("Cannot add connection, max connections reached for either node!\n");
    }
}

void printNetwork(Node** nodes, int nodeCount) {
    printf("Network Topology:\n");
    for (int i = 0; i < nodeCount; i++) {
        Node* node = nodes[i];
        printf("Node %s is connected to: ", node->name);
        for (int j = 0; j < node->connectionCount; j++) {
            printf("%s", node->connections[j]->name);
            if (j < node->connectionCount - 1) {
                printf(", ");
            }
        }
        printf("\n");
    }
}

void freeNetwork(Node** nodes, int nodeCount) {
    for (int i = 0; i < nodeCount; i++) {
        free(nodes[i]);
    }
}

int main() {
    Node* nodes[MAX_NODES];
    int nodeCount = 0;
    char command[100];

    printf("Welcome to the Network Topology Mapper! 🌐\n");
    printf("Commands: add <node_name>, connect <node1> <node2>, show, exit\n");

    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strncmp(command, "add ", 4) == 0) {
            char* nodeName = command + 4;
            if (nodeCount < MAX_NODES) {
                nodes[nodeCount++] = createNode(nodeName);
                printf("Node %s added to the network.\n", nodeName);
            } else {
                printf("Maximum node limit reached.\n");
            }
        } else if (strncmp(command, "connect ", 8) == 0) {
            char* node1 = command + 8;
            char* node2 = strchr(node1, ' '); // Find space
            if (node2) {
                *node2 = '\0'; // Split the strings
                node2++;
                Node* first = NULL;
                Node* second = NULL;

                for (int i = 0; i < nodeCount; i++) {
                    if (strcmp(nodes[i]->name, node1) == 0) first = nodes[i];
                    if (strcmp(nodes[i]->name, node2) == 0) second = nodes[i];
                }

                if (first && second) {
                    addConnection(first, second);
                    printf("Connection established between %s and %s.\n", first->name, second->name);
                } else {
                    printf("One or both nodes not found in the network.\n");
                }
            }
        } else if (strcmp(command, "show") == 0) {
            printNetwork(nodes, nodeCount);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Network Topology Mapper. Goodbye! 👋\n");
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }

    freeNetwork(nodes, nodeCount);
    return 0;
}