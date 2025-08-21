//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_VERTICES 20
#define INFINITY 100000

// Structure to represent a vertex in the cyberpunk city graph
typedef struct Vertex {
    char name[30];
    int id;
} Vertex;

// Structure to represent a cyberpunk city graph using an adjacency matrix
typedef struct Graph {
    Vertex vertices[MAX_VERTICES];
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

void initGraph(Graph *g) {
    g->numVertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++)
        for (int j = 0; j < MAX_VERTICES; j++)
            g->adjacencyMatrix[i][j] = 0;
}

void addVertex(Graph *g, char *name) {
    strncpy(g->vertices[g->numVertices].name, name, 30);
    g->vertices[g->numVertices].id = g->numVertices++;
}

void addEdge(Graph *g, int start, int end) {
    g->adjacencyMatrix[start][end] = 1;
    g->adjacencyMatrix[end][start] = 1; // For undirected graph
}

// Check if it's safe to assign a color to a vertex
bool isSafe(int v, int color[], Graph *g, int c) {
    for (int i = 0; i < g->numVertices; i++) {
        if (g->adjacencyMatrix[v][i] == 1 && color[i] == c) {
            return false;
        }
    }
    return true;
}

// Recursive utility function to solve the graph coloring problem
bool graphColoringUtil(Graph *g, int m, int color[], int v) {
    if (v == g->numVertices) {
        return true;
    }

    for (int c = 1; c <= m; c++) {
        if (isSafe(v, color, g, c)) {
            color[v] = c;
            if (graphColoringUtil(g, m, color, v + 1)) {
                return true;
            }
            color[v] = 0; // Backtrack
        }
    }
    return false;
}

// Main graph coloring function
bool graphColoring(Graph *g, int m) {
    int color[MAX_VERTICES];
    memset(color, 0, sizeof(color));
    if (!graphColoringUtil(g, m, color, 0)) {
        return false;
    }
    
    // Print solution
    printf("Colors assigned to the vertices:\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("Vertex %s: Color %d\n", g->vertices[i].name, color[i]);
    }
    return true;
}

int main() {
    Graph g;
    initGraph(&g);

    // In the neon-lit underworld, populate the graph with vertices
    addVertex(&g, "CyberCorp Tower");
    addVertex(&g, "Neon Alley");
    addVertex(&g, "Hackers' Haven");
    addVertex(&g, "Data Fort");
    addVertex(&g, "Chrome Avenue");
    addVertex(&g, "The Grid");
    addVertex(&g, "Byte Park");
    addVertex(&g, "Nano Labs");
    
    // Add edges representing connections in the cyber world
    addEdge(&g, 0, 1);
    addEdge(&g, 0, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 2, 3);
    addEdge(&g, 3, 4);
    addEdge(&g, 2, 5);
    addEdge(&g, 1, 6);
    addEdge(&g, 4, 7);
    
    int m = 3; // Number of colors available for our cyber-structures
    
    printf("Attempting to color the cyberpunk city using %d colors...\n", m);
    
    if (!graphColoring(&g, m)) {
        printf("Solution does not exist with %d colors.\n", m);
    }

    return 0;
}