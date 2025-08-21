//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_NODES 100

typedef struct Node {
    char name[MAX_NAME_LEN];
    struct Node* next;
} Node;

typedef struct Graph {
    int numNodes;
    Node* adjList[MAX_NODES];
} Graph;

// Function to create a new node
Node* createNode(const char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Error allocating memory!\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->name, name, MAX_NAME_LEN);
    newNode->next = NULL;
    return newNode;
}

// Function to create a new graph
Graph* createGraph() {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (graph == NULL) {
        fprintf(stderr, "Error allocating memory for graph!\n");
        exit(EXIT_FAILURE);
    }
    graph->numNodes = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        graph->adjList[i] = NULL;
    }
    return graph;
}

// Function to add an edge in the graph
void addEdge(Graph* graph, const char* srcName, const char* destName) {
    Node* destNode = createNode(destName);
    Node* srcNode = createNode(srcName);

    // Assume that srcIndex and destIndex are obtained through some mapping
    int srcIndex = -1, destIndex = -1;

    for (int i = 0; i < graph->numNodes; i++) {
        if (strcmp(graph->adjList[i]->name, srcName) == 0) {
            srcIndex = i;
        }
        if (strcmp(graph->adjList[i]->name, destName) == 0) {
            destIndex = i;
        }
    }

    if (srcIndex == -1) {
        graph->adjList[graph->numNodes++] = createNode(srcName);
        srcIndex = graph->numNodes - 1;
    }

    if (destIndex == -1) {
        graph->adjList[graph->numNodes++] = createNode(destName);
        destIndex = graph->numNodes - 1;
    }

    destNode->next = graph->adjList[srcIndex]->next;
    graph->adjList[srcIndex]->next = destNode;
}

// Function to print the graph
void printGraph(Graph* graph) {
    for (int i = 0; i < graph->numNodes; i++) {
        Node* temp = graph->adjList[i];
        printf("%s: ", temp->name);
        temp = temp->next;
        while (temp != NULL) {
            printf("%s -> ", temp->name);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

// Function to free the graph
void freeGraph(Graph* graph) {
    for (int i = 0; i < graph->numNodes; i++) {
        Node* temp = graph->adjList[i];
        while (temp != NULL) {
            Node* toFree = temp;
            temp = temp->next;
            free(toFree);
        }
    }
    free(graph);
}

int main() {
    Graph* myGraph = createGraph();

    addEdge(myGraph, "A", "B");
    addEdge(myGraph, "A", "C");
    addEdge(myGraph, "B", "D");
    addEdge(myGraph, "C", "D");
    addEdge(myGraph, "D", "E");
    addEdge(myGraph, "E", "F");
    
    printf("Graph Visualization:\n");
    printGraph(myGraph);

    freeGraph(myGraph);
    return 0;
}