//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node* next;
} Node;

typedef struct Graph {
    Node* adjList[MAX_NODES];
    int nodeCount;
} Graph;

void initializeGraph(Graph* graph) {
    graph->nodeCount = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        graph->adjList[i] = NULL;
    }
}

void addNode(Graph* graph, const char* name) {
    if (graph->nodeCount >= MAX_NODES) {
        printf("Maximum node limit reached. Cannot add more nodes.\n");
        return;
    }
    strcpy(graph->adjList[graph->nodeCount]->name, name);
    graph->nodeCount++;
}

void addEdge(Graph* graph, const char* src, const char* dest) {
    int srcIndex = -1, destIndex = -1;

    for (int i = 0; i < graph->nodeCount; i++) {
        if (strcmp(graph->adjList[i]->name, src) == 0) {
            srcIndex = i;
        }
        if (strcmp(graph->adjList[i]->name, dest) == 0) {
            destIndex = i;
        }
    }

    if (srcIndex == -1 || destIndex == -1) {
        printf("Error: One or both nodes not found in the graph.\n");
        return;
    }

    Node* newNode = (Node*) malloc(sizeof(Node));
    strcpy(newNode->name, dest);
    newNode->next = graph->adjList[srcIndex];
    graph->adjList[srcIndex] = newNode;

    // Since it’s an undirected graph, add the edge in both directions
    newNode = (Node*) malloc(sizeof(Node));
    strcpy(newNode->name, src);
    newNode->next = graph->adjList[destIndex];
    graph->adjList[destIndex] = newNode;
}

void printGraph(Graph* graph) {
    for (int i = 0; i < graph->nodeCount; i++) {
        printf("%s:", graph->adjList[i]->name);
        Node* temp = graph->adjList[i];
        while (temp != NULL) {
            printf(" -> %s", temp->name);
            temp = temp->next;
        }
        printf("\n");
    }
}

void freeGraph(Graph* graph) {
    for (int i = 0; i < graph->nodeCount; i++) {
        Node* temp = graph->adjList[i];
        while (temp != NULL) {
            Node* tempToFree = temp;
            temp = temp->next;
            free(tempToFree);
        }
    }
}

int main() {
    Graph graph;
    initializeGraph(&graph);

    addNode(&graph, "NodeA");
    addNode(&graph, "NodeB");
    addNode(&graph, "NodeC");

    addEdge(&graph, "NodeA", "NodeB");
    addEdge(&graph, "NodeA", "NodeC");
    addEdge(&graph, "NodeB", "NodeC");

    printGraph(&graph);

    freeGraph(&graph);
    return 0;
}