//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 50
#define MAX_EDGES 100

typedef struct {
    char name[50];
} Vertex;

typedef struct {
    Vertex vertices[MAX_VERTICES];
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    int vertexCount;
} Graph;

// Function to initialize the graph
void initializeGraph(Graph *g) {
    g->vertexCount = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjacencyMatrix[i][j] = 0;
        }
    }
}

// Function to add a vertex to the graph
void addVertex(Graph *g, char *name) {
    if (g->vertexCount < MAX_VERTICES) {
        strcpy(g->vertices[g->vertexCount].name, name);
        g->vertexCount++;
    } else {
        printf("Vertex limit reached!\n");
    }
}

// Function to add an edge between two vertices
void addEdge(Graph *g, char *from, char *to) {
    int fromIndex = -1, toIndex = -1;

    for (int i = 0; i < g->vertexCount; i++) {
        if (strcmp(g->vertices[i].name, from) == 0) {
            fromIndex = i;
        }
        if (strcmp(g->vertices[i].name, to) == 0) {
            toIndex = i;
        }
    }
    
    if (fromIndex != -1 && toIndex != -1) {
        g->adjacencyMatrix[fromIndex][toIndex] = 1; // Directed Graph
        g->adjacencyMatrix[toIndex][fromIndex] = 1; // Uncomment for an undirected graph
    } else {
        printf("One of the vertices does not exist!\n");
    }
}

// Function to display the graph
void displayGraph(Graph *g) {
    printf("Graph vertices:\n");
    for (int i = 0; i < g->vertexCount; i++) {
        printf("%s\n", g->vertices[i].name);
    }
    
    printf("\nAdjacency Matrix:\n");
    for (int i = 0; i < g->vertexCount; i++) {
        for (int j = 0; j < g->vertexCount; j++) {
            printf("%d ", g->adjacencyMatrix[i][j]);
        }
        printf("\n");
    }
}

// Main function to demonstrate the graph
int main() {
    Graph g;
    initializeGraph(&g);

    char *vertexNames[] = {
        "Capering Cat",
        "Dancing Dog",
        "Energetic Elephant",
        "Frolicking Fox",
        "Galloping Goat"
    };

    // Adding vertices
    for (int i = 0; i < 5; i++) {
        addVertex(&g, vertexNames[i]);
    }

    // Connecting vertices (adding edges)
    addEdge(&g, "Capering Cat", "Dancing Dog");
    addEdge(&g, "Capering Cat", "Energetic Elephant");
    addEdge(&g, "Dancing Dog", "Frolicking Fox");
    addEdge(&g, "Energetic Elephant", "Galloping Goat");
    addEdge(&g, "Frolicking Fox", "Capering Cat");

    // Displaying the graph
    displayGraph(&g);

    return 0;
}