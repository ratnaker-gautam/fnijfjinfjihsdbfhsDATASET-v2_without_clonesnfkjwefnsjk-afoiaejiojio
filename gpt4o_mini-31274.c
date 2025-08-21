//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_VERTICES 100

typedef struct {
    int vertices[MAX_VERTICES];
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

// Function to initialize the graph
void initializeGraph(Graph* g) {
    g->numVertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjacencyMatrix[i][j] = 0;
        }
    }
}

// Function to add a vertex
void addVertex(Graph* g, int vertex) {
    if (g->numVertices < MAX_VERTICES) {
        g->vertices[g->numVertices] = vertex;
        g->numVertices++;
    } else {
        printf("Graph is full. Cannot add more vertices.\n");
    }
}

// Function to add an edge
void addEdge(Graph* g, int startVertex, int endVertex) {
    int startIndex = -1, endIndex = -1;
    for (int i = 0; i < g->numVertices; i++) {
        if (g->vertices[i] == startVertex)
            startIndex = i;
        if (g->vertices[i] == endVertex)
            endIndex = i;
    }
    
    if (startIndex == -1 || endIndex == -1) {
        printf("One or both vertices not found. Cannot add edge.\n");
        return;
    }
    
    g->adjacencyMatrix[startIndex][endIndex] = 1;
    g->adjacencyMatrix[endIndex][startIndex] = 1; // For undirected graph
}

// Function to display the graph
void displayGraph(Graph* g) {
    printf("Graph adjacency matrix:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            printf("%d ", g->adjacencyMatrix[i][j]);
        }
        printf("\n");
    }
}

// Depth-First Search recursive function
void DFSUtil(Graph* g, int vertexIndex, bool visited[]) {
    visited[vertexIndex] = true;
    printf("%d ", g->vertices[vertexIndex]);

    for (int i = 0; i < g->numVertices; i++) {
        if (g->adjacencyMatrix[vertexIndex][i] == 1 && !visited[i]) {
            DFSUtil(g, i, visited);
        }
    }
}

// Function to start Depth-First Search
void DFS(Graph* g, int startVertex) {
    bool visited[MAX_VERTICES] = {false};
    int startIndex = -1;

    for (int i = 0; i < g->numVertices; i++) {
        if (g->vertices[i] == startVertex) {
            startIndex = i;
            break;
        }
    }

    if (startIndex == -1) {
        printf("Start vertex not found.\n");
        return;
    }

    printf("Depth-First Search starting from %d:\n", startVertex);
    DFSUtil(g, startIndex, visited);
    printf("\n");
}

// Main function to demonstrate the graph
int main() {
    Graph g;
    initializeGraph(&g);

    printf("Adding vertices...\n");
    addVertex(&g, 1);
    addVertex(&g, 2);
    addVertex(&g, 3);
    addVertex(&g, 4);
    addVertex(&g, 5);

    printf("Adding edges...\n");
    addEdge(&g, 1, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 2, 4);
    addEdge(&g, 3, 5);
    addEdge(&g, 4, 5);

    displayGraph(&g);
    
    DFS(&g, 1);

    return 0;
}