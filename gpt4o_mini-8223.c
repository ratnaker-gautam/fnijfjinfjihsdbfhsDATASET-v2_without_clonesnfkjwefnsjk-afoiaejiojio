//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: random
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100
#define TRUE 1
#define FALSE 0

typedef struct {
    int adj[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

// Function to initialize a graph
void initGraph(Graph *g, int vertices) {
    g->numVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->adj[i][j] = 0;
        }
    }
}

// Function to add an edge to the graph
void addEdge(Graph *g, int src, int dest) {
    g->adj[src][dest] = 1;
    g->adj[dest][src] = 1; // Undirected graph
}

// Function to print the adjacency matrix of the graph
void printGraph(Graph *g) {
    printf("Adjacency Matrix of the Graph:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            printf("%d ", g->adj[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the current color assignment is safe for vertex
int isSafe(int vertex, Graph *g, int *colors, int color) {
    for (int i = 0; i < g->numVertices; i++) {
        if (g->adj[vertex][i] == 1 && colors[i] == color) {
            return FALSE;
        }
    }
    return TRUE;
}

// Recursive function to solve the m-coloring problem
int graphColoringUtil(Graph *g, int m, int *colors, int vertex) {
    if (vertex == g->numVertices) {
        return TRUE; // All vertices are colored
    }

    for (int color = 1; color <= m; color++) {
        if (isSafe(vertex, g, colors, color)) {
            colors[vertex] = color; // Assign color to vertex

            if (graphColoringUtil(g, m, colors, vertex + 1)) {
                return TRUE; // Proceed with next vertex
            }

            colors[vertex] = 0; // Backtrack
        }
    }
    return FALSE; // No solution found
}

// Main function to solve the m-coloring problem
void graphColoring(Graph *g, int m) {
    int colors[MAX_VERTICES] = {0};

    if (graphColoringUtil(g, m, colors, 0) == FALSE) {
        printf("Solution does not exist\n");
    } else {
        printf("Solution exists: Assigned colors are:\n");
        for (int i = 0; i < g->numVertices; i++) {
            printf("Vertex %d -> Color %d\n", i, colors[i]);
        }
    }
}

// Function to create a sample graph and call the coloring function
void createSampleGraphAndColor() {
    Graph g;
    
    initGraph(&g, 5);
    addEdge(&g, 0, 1);
    addEdge(&g, 0, 2);
    addEdge(&g, 1, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 2, 3);
    addEdge(&g, 3, 4);

    printGraph(&g);
    int m = 3; // Number of colors
    graphColoring(&g, m);
}

int main() {
    printf("Graph Coloring Problem Solver\n");
    createSampleGraphAndColor();
    return 0;
}