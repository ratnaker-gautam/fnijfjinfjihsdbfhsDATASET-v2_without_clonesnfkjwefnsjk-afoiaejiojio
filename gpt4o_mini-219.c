//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 10

typedef struct Graph {
    int adjacencyMatrix[MAX_NODES][MAX_NODES];
    int numberOfNodes;
} Graph;

// Function to initialize the graph
void initializeGraph(Graph* g, int nodes) {
    g->numberOfNodes = nodes;
    for (int i = 0; i < nodes; i++) {
        for (int j = 0; j < nodes; j++) {
            g->adjacencyMatrix[i][j] = 0; // Initialize with 0
        }
    }
}

// Function to add an edge to the graph
void addEdge(Graph* g, int source, int destination) {
    if (source >= g->numberOfNodes || destination >= g->numberOfNodes) {
        printf("Error: Edge cannot be added, node index out of bounds\n");
        return;
    }
    g->adjacencyMatrix[source][destination] = 1; // Direction from source to destination
    g->adjacencyMatrix[destination][source] = 1; // Comment this line for directed graph
}

// Function to print the adjacency matrix representation of the graph
void printGraph(Graph* g) {
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < g->numberOfNodes; i++) {
        for (int j = 0; j < g->numberOfNodes; j++) {
            printf("%d ", g->adjacencyMatrix[i][j]);
        }
        printf("\n");
    }
}

// Function to perform Depth First Search
void DFS(Graph* g, int node, int visited[]) {
    visited[node] = 1; // Mark the current node as visited
    printf("Visited: %d\n", node);

    for (int i = 0; i < g->numberOfNodes; i++) {
        if (g->adjacencyMatrix[node][i] == 1 && !visited[i]) {
            DFS(g, i, visited);
        }
    }
}

// Function to perform Breadth First Search
void BFS(Graph* g, int startNode) {
    int visited[MAX_NODES] = {0};
    int queue[MAX_NODES], front = 0, rear = -1;
    
    visited[startNode] = 1; // Mark the start node as visited
    queue[++rear] = startNode; // Enqueue the start node

    while (front <= rear) {
        int currentNode = queue[front++];
        printf("Visited: %d\n", currentNode);

        for (int i = 0; i < g->numberOfNodes; i++) {
            if (g->adjacencyMatrix[currentNode][i] == 1 && !visited[i]) {
                visited[i] = 1; // Mark as visited
                queue[++rear] = i; // Enqueue
            }
        }
    }
}

// Main function to execute the graph example
int main() {
    Graph g;
    initializeGraph(&g, 5); // Create a graph with 5 nodes

    addEdge(&g, 0, 1);
    addEdge(&g, 0, 2);
    addEdge(&g, 1, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 3, 4);
    
    printGraph(&g);

    printf("\nDepth First Search starting from node 0:\n");
    int visitedDFS[MAX_NODES] = {0};
    DFS(&g, 0, visitedDFS);

    printf("\nBreadth First Search starting from node 0:\n");
    BFS(&g, 0);

    return 0;
}