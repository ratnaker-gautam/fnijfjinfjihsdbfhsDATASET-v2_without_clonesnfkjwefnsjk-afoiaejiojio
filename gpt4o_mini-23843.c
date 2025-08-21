//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 10

typedef struct Vertex {
    char name[50];
    int isHaunted; // 0 for not haunted, 1 for haunted
} Vertex;

typedef struct Graph {
    Vertex vertices[MAX_VERTICES];
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    int vertexCount;
} Graph;

// Funny function to check if a vertex is haunted
int isThereAGhost(char *vertexName) {
    return (strstr(vertexName, "Haunted") != NULL);
}

// Initialize the graph
void initializeGraph(Graph *g) {
    g->vertexCount = 0;

    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjacencyMatrix[i][j] = 0; // No edges yet
        }
    }
}

// Add a vertex and determine if it's haunted
void addVertex(Graph *g, char *name) {
    if (g->vertexCount < MAX_VERTICES) {
        strcpy(g->vertices[g->vertexCount].name, name);
        g->vertices[g->vertexCount].isHaunted = isThereAGhost(name);
        g->vertexCount++;
        printf("Added vertex '%s'. %s\n", name, g->vertices[g->vertexCount - 1].isHaunted ? "Boo! It's haunted!" : "Safe and sound.");
    } else {
        printf("No more room for ghosts! I mean, vertices...\n");
    }
}

// Add an edge between two vertices
void addEdge(Graph *g, int from, int to) {
    if (from >= 0 && from < g->vertexCount && to >= 0 && to < g->vertexCount) {
        g->adjacencyMatrix[from][to] = 1;
        g->adjacencyMatrix[to][from] = 1; // Since it's an undirected graph
        printf("Added an eerie connection between '%s' and '%s'!\n", g->vertices[from].name, g->vertices[to].name);
    } else {
        printf("Those ghostly indices don't exist!\n");
    }
}

// Print the graph in a spooky way
void printGraph(Graph *g) {
    printf("\nSpooky Graph Representation:\n");
    for (int i = 0; i < g->vertexCount; i++) {
        printf("%s (haunted: %s): ", g->vertices[i].name, g->vertices[i].isHaunted ? "Yes" : "No");
        for (int j = 0; j < g->vertexCount; j++) {
            if (g->adjacencyMatrix[i][j]) {
                printf(" -> %s ", g->vertices[j].name);
            }
        }
        printf("\n");
    }
}

// Scary main function
int main() {
    Graph g;
    initializeGraph(&g);

    // Add some funny vertices
    addVertex(&g, "Ghost House");
    addVertex(&g, "Chill Hill");
    addVertex(&g, "Scary Spice");
    addVertex(&g, "The Abandoned Circus");
    addVertex(&g, "Mysterious Forest");
    
    // Add some ghosts, oops, I mean edges!
    addEdge(&g, 0, 1);
    addEdge(&g, 1, 2);
    addEdge(&g, 0, 3);
    addEdge(&g, 3, 4);
    
    // Print the ghoulish graph
    printGraph(&g);

    // Let's try to keep it lively in here.
    printf("Hooray! The party continues as long as the ghosts are having fun!\n");
    return 0;
}