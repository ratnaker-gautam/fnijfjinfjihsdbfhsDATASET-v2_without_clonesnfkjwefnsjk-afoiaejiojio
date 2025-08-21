//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

typedef struct {
    int vertices[MAX_VERTICES];
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

// Function prototypes
void initializeGraph(Graph* g);
void addVertex(Graph* g, int vertex);
void addEdge(Graph* g, int src, int dest);
void printGraph(Graph* g);
void depthFirstSearch(Graph* g, int vertex, int* visited);
void breadthFirstSearch(Graph* g, int startVertex);
void freeGraph(Graph* g);

int main() {
    Graph g;
    initializeGraph(&g);

    // Adding vertices
    for (int i = 0; i < 5; i++) {
        addVertex(&g, i);
    }

    // Adding edges
    addEdge(&g, 0, 1);
    addEdge(&g, 0, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 1, 4);
    addEdge(&g, 2, 4);
    addEdge(&g, 3, 4);

    // Print graph
    printGraph(&g);

    // Perform Depth First Search
    printf("\nDepth First Search starting from vertex 0:\n");
    int visited[MAX_VERTICES] = {0};
    depthFirstSearch(&g, 0, visited);

    // Perform Breadth First Search
    printf("\nBreadth First Search starting from vertex 0:\n");
    breadthFirstSearch(&g, 0);

    // Free allocated resources
    freeGraph(&g);
    return 0;
}

void initializeGraph(Graph* g) {
    g->numVertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        g->vertices[i] = -1;
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjacencyMatrix[i][j] = 0;
        }
    }
}

void addVertex(Graph* g, int vertex) {
    if (g->numVertices < MAX_VERTICES) {
        g->vertices[g->numVertices] = vertex;
        g->numVertices++;
    } else {
        printf("Maximum vertices limit reached!\n");
    }
}

void addEdge(Graph* g, int src, int dest) {
    if (src >= 0 && src < g->numVertices && dest >= 0 && dest < g->numVertices) {
        g->adjacencyMatrix[src][dest] = 1;
        g->adjacencyMatrix[dest][src] = 1; // For undirected graph
    } else {
        printf("Invalid edge between %d and %d\n", src, dest);
    }
}

void printGraph(Graph* g) {
    printf("Graph Adjacency Matrix:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            printf("%d ", g->adjacencyMatrix[i][j]);
        }
        printf("\n");
    }

    printf("Vertices: ");
    for (int i = 0; i < g->numVertices; i++) {
        printf("%d ", g->vertices[i]);
    }
    printf("\n");
}

void depthFirstSearch(Graph* g, int vertex, int* visited) {
    visited[vertex] = 1;
    printf("%d ", vertex);

    for (int i = 0; i < g->numVertices; i++) {
        if (g->adjacencyMatrix[vertex][i] == 1 && !visited[i]) {
            depthFirstSearch(g, i, visited);
        }
    }
}

void breadthFirstSearch(Graph* g, int startVertex) {
    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES];
    int front = -1, rear = -1;

    visited[startVertex] = 1;
    queue[++rear] = startVertex;

    while (front < rear) {
        int currentVertex = queue[++front];
        printf("%d ", currentVertex);

        for (int i = 0; i < g->numVertices; i++) {
            if (g->adjacencyMatrix[currentVertex][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
    }
}

void freeGraph(Graph* g) {
    // Nothing special to free in this case, but structure for future developments
    g->numVertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        g->vertices[i] = -1;
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjacencyMatrix[i][j] = 0;
        }
    }
}