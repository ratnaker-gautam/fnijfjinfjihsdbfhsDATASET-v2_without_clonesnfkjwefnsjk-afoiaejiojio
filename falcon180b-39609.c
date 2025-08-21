//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Node structure
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Graph structure
typedef struct Graph {
    int V;
    Node **adj;
} Graph;

// Function to create a node
Node* newNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    return node;
}

// Function to create a graph
Graph* createGraph(int V) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->V = V;
    graph->adj = (Node**)malloc(V * sizeof(Node*));
    for (int i = 0; i < V; i++) {
        graph->adj[i] = NULL;
    }
    return graph;
}

// Function to add an edge to the graph
void addEdge(Graph* graph, int u, int v) {
    Node* node = newNode(v);
    node->next = graph->adj[u];
    graph->adj[u] = node;
}

// Function to perform depth-first search on the graph
void DFS(Graph* graph, int start) {
    bool visited[graph->V];
    for (int i = 0; i < graph->V; i++) {
        visited[i] = false;
    }
    DFSUtil(graph, start, visited);
}

// Helper function for DFS
void DFSUtil(Graph* graph, int v, bool visited[]) {
    visited[v] = true;
    printf("%d ", v);
    Node* temp = graph->adj[v];
    while (temp!= NULL) {
        int u = temp->data;
        if (!visited[u]) {
            DFSUtil(graph, u, visited);
        }
        temp = temp->next;
    }
}

// Main function
int main() {
    Graph* graph = createGraph(5);
    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 3);
    addEdge(graph, 2, 3);
    addEdge(graph, 2, 4);
    DFS(graph, 0);
    return 0;
}