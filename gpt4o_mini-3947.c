//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LEN 50

typedef struct Vertex {
    char name[MAX_NAME_LEN];
    int neonLights;  // Number of neon lights illuminating this node
} Vertex;

typedef struct Edge {
    int src;
    int dest;
    int securityLevel;  // Represents how well-protected the path is
} Edge;

typedef struct Graph {
    Vertex vertices[MAX_NODES];
    Edge edges[MAX_NODES * MAX_NODES];
    int vertexCount;
    int edgeCount;
} Graph;

void initGraph(Graph* g) {
    g->vertexCount = 0;
    g->edgeCount = 0;
}

void addVertex(Graph* g, const char* name, int neonLights) {
    if (g->vertexCount < MAX_NODES) {
        strcpy(g->vertices[g->vertexCount].name, name);
        g->vertices[g->vertexCount].neonLights = neonLights;
        g->vertexCount++;
    } else {
        printf("Max vertex limit reached.\n");
    }
}

void addEdge(Graph* g, int src, int dest, int securityLevel) {
    if (g->edgeCount < MAX_NODES * MAX_NODES && src < g->vertexCount && dest < g->vertexCount) {
        g->edges[g->edgeCount].src = src;
        g->edges[g->edgeCount].dest = dest;
        g->edges[g->edgeCount].securityLevel = securityLevel;
        g->edgeCount++;
    } else {
        printf("Max edge limit reached or invalid nodes.\n");
    }
}

void displayGraph(Graph* g) {
    printf("=== Cyberpunk City Graph ===\n");
    for (int i = 0; i < g->vertexCount; i++) {
        printf("Vertex %d: %s (Neon Lights: %d)\n", 
               i, g->vertices[i].name, g->vertices[i].neonLights);
    }
    
    printf("\nEdges (Dark Alleys):\n");
    for (int i = 0; i < g->edgeCount; i++) {
        printf("From %s to %s (Security Level: %d)\n",
               g->vertices[g->edges[i].src].name,
               g->vertices[g->edges[i].dest].name,
               g->edges[i].securityLevel);
    }
}

void traversal(Graph* g, int start) {
    if (start >= g->vertexCount) {
        printf("Starting point invalid.\n");
        return;
    }
    
    printf("\nStarting at the Neon District: %s\n", g->vertices[start].name);
    for (int i = 0; i < g->edgeCount; i++) {
        if (g->edges[i].src == start) {
            printf("Hacking through alley to %s...\n", 
                   g->vertices[g->edges[i].dest].name);
            printf("Security level: %d\n", g->edges[i].securityLevel);
        }
    }
}

int main() {
    Graph cyberGraph;
    initGraph(&cyberGraph);
    
    addVertex(&cyberGraph, "Neon District", 20);
    addVertex(&cyberGraph, "Cybernetic Plaza", 15);
    addVertex(&cyberGraph, "The Dark Alley", 5);
    addVertex(&cyberGraph, "Hacker Haven", 25);
    
    addEdge(&cyberGraph, 0, 1, 1);
    addEdge(&cyberGraph, 0, 2, 3);
    addEdge(&cyberGraph, 1, 3, 2);
    addEdge(&cyberGraph, 2, 3, 1);
    
    displayGraph(&cyberGraph);
    
    traversal(&cyberGraph, 0);
    
    return 0;
}