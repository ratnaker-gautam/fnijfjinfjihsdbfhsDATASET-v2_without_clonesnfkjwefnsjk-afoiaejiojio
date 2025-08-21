//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of nodes in the graph
#define MAX_NODES 1000

typedef struct {
    int data;
    bool visited;
    int parent;
} Node;

void initializeGraph(Node* graph, int numNodes) {
    for (int i = 0; i < numNodes; i++) {
        graph[i].data = i;
        graph[i].visited = false;
        graph[i].parent = -1;
    }
}

void addEdge(Node* graph, int node1, int node2) {
    graph[node1].parent = node2;
}

void printGraph(Node* graph, int numNodes) {
    for (int i = 0; i < numNodes; i++) {
        if (!graph[i].visited) {
            printf("Node %d: Data - %d, Parent - %d\n", i, graph[i].data, graph[i].parent);
        }
    }
}

void traverseGraph(Node* graph, int numNodes, int startNode) {
    printf("Starting traversal from node %d\n", startNode);
    graph[startNode].visited = true;

    for (int i = 0; i < numNodes; i++) {
        if (graph[i].parent == startNode &&!graph[i].visited) {
            printf("Visiting node %d\n", i);
            graph[i].visited = true;
            traverseGraph(graph, numNodes, i);
        }
    }
}

int main() {
    // Initialize the graph with 10 nodes
    Node graph[MAX_NODES];
    initializeGraph(graph, 10);

    // Add edges between nodes
    addEdge(graph, 0, 1);
    addEdge(graph, 1, 2);
    addEdge(graph, 2, 3);
    addEdge(graph, 3, 4);
    addEdge(graph, 4, 5);
    addEdge(graph, 5, 6);
    addEdge(graph, 6, 7);
    addEdge(graph, 7, 8);
    addEdge(graph, 8, 9);

    // Print the graph
    printf("Graph before traversal:\n");
    printGraph(graph, 10);

    // Traverse the graph starting from node 0
    traverseGraph(graph, 10, 0);

    return 0;
}