//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 30

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    int id;
    struct Node* next;
} Node;

typedef struct Graph {
    int adjMatrix[MAX_NODES][MAX_NODES];
    Node* nodeList[MAX_NODES];
    int nodeCount;
} Graph;

void initGraph(Graph* g) {
    g->nodeCount = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        g->nodeList[i] = NULL;
        for (int j = 0; j < MAX_NODES; j++) {
            g->adjMatrix[i][j] = 0;
        }
    }
}

Node* createNode(char* name, int id) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) exit(EXIT_FAILURE);
    strcpy(newNode->name, name);
    newNode->id = id;
    newNode->next = NULL;
    return newNode;
}

void addNode(Graph* g, char* name) {
    if (g->nodeCount >= MAX_NODES) {
        printf("Graph node limit reached!\n");
        return;
    }
    Node* newNode = createNode(name, g->nodeCount);
    g->nodeList[g->nodeCount] = newNode;
    g->nodeCount++;
}

void addEdge(Graph* g, int src, int dest) {
    if (src >= g->nodeCount || dest >= g->nodeCount) {
        printf("Invalid node IDs!\n");
        return;
    }
    g->adjMatrix[src][dest] = 1;
    g->adjMatrix[dest][src] = 1; // For undirected graph
}

void displayGraph(Graph* g) {
    printf("Graph representation:\n");
    for (int i = 0; i < g->nodeCount; i++) {
        printf("Node %d (%s): ", g->nodeList[i]->id, g->nodeList[i]->name);
        for (int j = 0; j < g->nodeCount; j++) {
            if (g->adjMatrix[i][j]) {
                printf("%s (ID: %d) ", g->nodeList[j]->name, g->nodeList[j]->id);
            }
        }
        printf("\n");
    }
}

void freeGraph(Graph* g) {
    for (int i = 0; i < g->nodeCount; i++) {
        free(g->nodeList[i]);
    }
}

int main() {
    Graph g;
    initGraph(&g);

    addNode(&g, "Router_A");
    addNode(&g, "Switch_A");
    addNode(&g, "Server_A");
    addNode(&g, "Router_B");
    addNode(&g, "Switch_B");
    addNode(&g, "Server_B");

    addEdge(&g, 0, 1); // Router_A <-> Switch_A
    addEdge(&g, 0, 2); // Router_A <-> Server_A
    addEdge(&g, 3, 4); // Router_B <-> Switch_B
    addEdge(&g, 3, 5); // Router_B <-> Server_B
    addEdge(&g, 1, 4); // Switch_A <-> Switch_B
    addEdge(&g, 2, 5); // Server_A <-> Server_B

    displayGraph(&g);
    freeGraph(&g);

    return 0;
}