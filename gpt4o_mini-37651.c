//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 50
#define MAX_EDGES 100

typedef struct {
    int vertices[MAX_VERTICES]; // Array to hold vertices
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES]; // Adjacency matrix
    int numVertices; // Number of vertices
    int numEdges; // Number of edges
} Graph;

// Function to initialize the graph
void initializeGraph(Graph *g) {
    g->numVertices = 0;
    g->numEdges = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjacencyMatrix[i][j] = 0; // Initialize adjacency matrix to 0
        }
    }
}

// Function to add a vertex to the graph
void addVertex(Graph *g, int vertex) {
    if (g->numVertices < MAX_VERTICES) {
        g->vertices[g->numVertices++] = vertex; // Add vertex to the array
        printf("Vertex %d added to the graph.\n", vertex);
    } else {
        printf("Graph reached maximum vertex limit.\n");
    }
}

// Function to add an edge to the graph
void addEdge(Graph *g, int source, int destination) {
    int srcIndex = -1, destIndex = -1;
    
    // Find the indices of the source and destination vertices
    for (int i = 0; i < g->numVertices; i++) {
        if (g->vertices[i] == source) {
            srcIndex = i;
        }
        if (g->vertices[i] == destination) {
            destIndex = i;
        }
    }

    // If both vertices are found
    if (srcIndex != -1 && destIndex != -1) {
        g->adjacencyMatrix[srcIndex][destIndex] = 1; // Create edge in the matrix
        g->adjacencyMatrix[destIndex][srcIndex] = 1; // For undirected graph
        g->numEdges++;
        printf("Edge added between vertex %d and vertex %d.\n", source, destination);
    } else {
        printf("One or both vertices not found in the graph.\n");
    }
}

// Function to display the graph
void displayGraph(Graph *g) {
    printf("Graph representation:\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("Vertex %d: ", g->vertices[i]);
        for (int j = 0; j < g->numVertices; j++) {
            if (g->adjacencyMatrix[i][j] == 1) {
                printf("%d ", g->vertices[j]); // Print connected vertices
            }
        }
        printf("\n");
    }
}

// Function to perform Depth-First Search
void depthFirstSearch(Graph *g, int vertex, int visited[]) {
    visited[vertex] = 1; // Mark the vertex as visited
    printf("%d ", g->vertices[vertex]);

    int index = -1;
    for (int i = 0; i < g->numVertices; i++) {
        if (g->vertices[i] == vertex) {
            index = i;
            break;
        }
    }

    for (int j = 0; j < g->numVertices; j++) {
        if (g->adjacencyMatrix[index][j] == 1 && !visited[j]) {
            depthFirstSearch(g, g->vertices[j], visited); // Recursive DFS call
        }
    }
}

// Function to start DFS from a vertex
void startDFS(Graph *g, int startVertex) {
    int visited[MAX_VERTICES] = {0}; // Array to track visited vertices
    printf("Depth-First Search starting from vertex %d:\n", startVertex);
    depthFirstSearch(g, startVertex, visited);
    printf("\n");
}

// Driver program to demonstrate graph functionality
int main() {
    Graph g;
    initializeGraph(&g);

    // Adding vertices
    addVertex(&g, 1);
    addVertex(&g, 2);
    addVertex(&g, 3);
    addVertex(&g, 4);
    addVertex(&g, 5);

    // Adding edges
    addEdge(&g, 1, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 2, 4);
    addEdge(&g, 3, 4);
    addEdge(&g, 4, 5);

    // Display the graph
    displayGraph(&g);
    
    // Performing DFS
    startDFS(&g, 1);

    return 0;
}