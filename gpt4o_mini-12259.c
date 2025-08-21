//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 20

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node* next;
} Node;

typedef struct Graph {
    Node* adjList[MAX_NODES];
    int nodeCount;
} Graph;

// Function to create a new node
Node* createNode(const char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        perror("Failed to create node");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->name, name, MAX_NAME_LENGTH);
    newNode->next = NULL;
    return newNode;
}

// Function to create a graph
Graph* createGraph() {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (graph == NULL) {
        perror("Failed to create graph");
        exit(EXIT_FAILURE);
    }
    graph->nodeCount = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        graph->adjList[i] = NULL;
    }
    return graph;
}

// Function to add a node to the graph
void addNode(Graph* graph, const char* name) {
    if (graph->nodeCount >= MAX_NODES) {
        printf("Max nodes reached! Cannot add more.\n");
        return;
    }

    Node* newNode = createNode(name);
    graph->adjList[graph->nodeCount++] = newNode;
    printf("Node %s added to the graph!\n", name);
}

// Function to connect two nodes
void connectNodes(Graph* graph, const char* src, const char* dest) {
    Node* srcNode = NULL;
    Node* destNode = NULL;

    for (int i = 0; i < graph->nodeCount; i++) {
        if (strcmp(graph->adjList[i]->name, src) == 0) {
            srcNode = graph->adjList[i];
        }
        if (strcmp(graph->adjList[i]->name, dest) == 0) {
            destNode = graph->adjList[i];
        }
    }

    if (srcNode == NULL || destNode == NULL) {
        printf("One or both nodes not found!\n");
        return;
    }

    Node* temp = createNode(dest);
    temp->next = srcNode->next;
    srcNode->next = temp;
    printf("Connection established from %s to %s!\n", src, dest);
}

// Function to display the graph
void displayGraph(Graph* graph) {
    printf("\nNetwork Topology:\n");

    for (int i = 0; i < graph->nodeCount; i++) {
        Node* node = graph->adjList[i];
        printf("%s -> ", node->name);
        Node* neighbor = node->next;
        while (neighbor != NULL) {
            printf("%s ", neighbor->name);
            neighbor = neighbor->next;
        }
        printf("\n");
    }
}

// Function to free the graph
void freeGraph(Graph* graph) {
    for (int i = 0; i < graph->nodeCount; i++) {
        Node* current = graph->adjList[i];
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(graph);
}

int main() {
    Graph* graph = createGraph();
    
    addNode(graph, "Router1");
    addNode(graph, "SwitchA");
    addNode(graph, "ServerX");
    addNode(graph, "Client1");

    connectNodes(graph, "Router1", "SwitchA");
    connectNodes(graph, "SwitchA", "ServerX");
    connectNodes(graph, "SwitchA", "Client1");

    displayGraph(graph);
    
    // Clean up the resources
    freeGraph(graph);
    
    return 0;
}