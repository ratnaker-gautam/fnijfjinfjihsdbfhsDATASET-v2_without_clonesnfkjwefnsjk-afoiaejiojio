//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100

// Structure to represent a graph
typedef struct {
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

// Function to initialize the graph
void initGraph(Graph *g, int vertices) {
    g->numVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->adjacencyMatrix[i][j] = 0; // No edges by default
        }
    }
}

// Function to add an edge to the graph
void addEdge(Graph *g, int src, int dest) {
    if (src < g->numVertices && dest < g->numVertices) {
        g->adjacencyMatrix[src][dest] = 1; // Unidirectional edge from src to dest
        g->adjacencyMatrix[dest][src] = 1; // Uncomment this line if the graph is undirected
    } else {
        printf("Error: Vertex does not exist!\n");
    }
}

// Function to display the adjacency matrix of the graph
void displayGraph(Graph *g) {
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            printf("%d ", g->adjacencyMatrix[i][j]);
        }
        printf("\n");
    }
}

// Function to perform DFS on the graph
void DFSUtil(Graph *g, int vertex, bool visited[]) {
    visited[vertex] = true;
    printf("%d ", vertex);

    for (int i = 0; i < g->numVertices; i++) {
        if (g->adjacencyMatrix[vertex][i] == 1 && !visited[i]) {
            DFSUtil(g, i, visited);
        }
    }
}

// Function to start DFS
void DFS(Graph *g, int startVertex) {
    bool visited[MAX_VERTICES] = { false }; // Track visited vertices
    printf("Depth First Search starting from vertex %d:\n", startVertex);
    DFSUtil(g, startVertex, visited);
    printf("\n");
}

// Function to perform BFS on the graph
void BFS(Graph *g, int startVertex) {
    bool visited[MAX_VERTICES] = { false }; // Track visited vertices
    int queue[MAX_VERTICES];
    int front = 0, rear = -1;

    visited[startVertex] = true;
    queue[++rear] = startVertex;

    printf("Breadth First Search starting from vertex %d:\n", startVertex);
    
    while (front <= rear) {
        int currentVertex = queue[front++];
        printf("%d ", currentVertex);

        for (int i = 0; i < g->numVertices; i++) {
            if (g->adjacencyMatrix[currentVertex][i] == 1 && !visited[i]) {
                visited[i] = true;
                queue[++rear] = i;
            }
        }
    }
    printf("\n");
}

// Main function to demonstrate graph functionalities
int main() {
    Graph g;
    int vertices = 5;

    initGraph(&g, vertices);
    
    addEdge(&g, 0, 1);
    addEdge(&g, 0, 4);
    addEdge(&g, 1, 4);
    addEdge(&g, 1, 3);
    addEdge(&g, 3, 4);
    addEdge(&g, 1, 2);
    addEdge(&g, 2, 3);

    displayGraph(&g);
    
    int startVertex = 0;
    DFS(&g, startVertex);
    BFS(&g, startVertex);

    return 0;
}