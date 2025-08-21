//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define NODE_NAME_LEN 20

typedef struct Node {
    char name[NODE_NAME_LEN];
    struct Node* next;
} Node;

typedef struct Graph {
    Node* adjacencyList[MAX_NODES];
    int numNodes;
} Graph;

void initializeGraph(Graph* g) {
    for (int i = 0; i < MAX_NODES; i++) {
        g->adjacencyList[i] = NULL;
    }
    g->numNodes = 0;
}

Node* createNode(char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->name, name);
    newNode->next = NULL;
    return newNode;
}

void addNode(Graph* g, char* name) {
    if (g->numNodes >= MAX_NODES) {
        printf("Maximum number of nodes reached.\n");
        return;
    }
    Node* newNode = createNode(name);
    g->adjacencyList[g->numNodes++] = newNode;
    printf("Node %s added to the network!\n", name);
}

void connectNodes(Graph* g, char* name1, char* name2) {
    Node* node1 = NULL;
    Node* node2 = NULL;

    for (int i = 0; i < g->numNodes; i++) {
        if (strcmp(g->adjacencyList[i]->name, name1) == 0) {
            node1 = g->adjacencyList[i];
        }
        if (strcmp(g->adjacencyList[i]->name, name2) == 0) {
            node2 = g->adjacencyList[i];
        }
    }

    if (!node1 || !node2) {
        printf("One or both nodes not found in the network!\n");
        return;
    }

    Node* temp = node1->next;
    node1->next = node2;
    node2->next = temp;

    printf("Connected %s and %s!\n", name1, name2);
}

void printNetworkTopology(Graph* g) {
    printf("\n--- Network Topology ---\n");
    for (int i = 0; i < g->numNodes; i++) {
        Node* curr = g->adjacencyList[i];
        printf("%s -> ", curr->name);
        Node* connection = curr->next;
        while (connection) {
            printf("%s -> ", connection->name);
            connection = connection->next;
        }
        printf("NULL\n");
    }
}

void freeGraph(Graph* g) {
    for (int i = 0; i < g->numNodes; i++) {
        free(g->adjacencyList[i]);
    }
}

int main() {
    Graph g;
    initializeGraph(&g);
    
    printf("Welcome to the C Network Topology Mapper!\n");

    while (1) {
        printf("\nPlease choose an action:\n");
        printf("1. Add Node\n");
        printf("2. Connect Nodes\n");
        printf("3. Print Network Topology\n");
        printf("4. Exit\n");
        printf("Your choice: ");
        
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char name[NODE_NAME_LEN];
                printf("Enter node name: ");
                scanf("%s", name);
                addNode(&g, name);
                break;
            }
            case 2: {
                char name1[NODE_NAME_LEN], name2[NODE_NAME_LEN];
                printf("Enter first node name: ");
                scanf("%s", name1);
                printf("Enter second node name: ");
                scanf("%s", name2);
                connectNodes(&g, name1, name2);
                break;
            }
            case 3:
                printNetworkTopology(&g);
                break;
            case 4:
                freeGraph(&g);
                printf("Exiting the network mapper. Bye!\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
}