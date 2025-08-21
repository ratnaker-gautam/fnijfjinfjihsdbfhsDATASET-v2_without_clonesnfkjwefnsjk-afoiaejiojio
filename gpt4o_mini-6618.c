//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100
#define MAX_EDGES 1000

typedef struct {
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    char vertexNames[MAX_VERTICES][20];
    int vertexCount;
    int edgeCount;
} Graph;

// Function prototypes
void initGraph(Graph *g);
void addVertex(Graph *g, const char *name);
void addEdge(Graph *g, const char *startVertex, const char *endVertex, int weight);
void displayGraph(const Graph *g);
void displayVertices(const Graph *g);
int getVertexIndex(const Graph *g, const char *vertexName);

int main() {
    Graph g;
    initGraph(&g);

    int choice;
    char name[20];
    char start[20], end[20];
    int weight;

    while (1) {
        printf("\nGraph Menu:\n");
        printf("1. Add Vertex\n");
        printf("2. Add Edge\n");
        printf("3. Display Graph\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter vertex name: ");
                scanf("%s", name);
                addVertex(&g, name);
                break;
            case 2:
                printf("Enter start vertex: ");
                scanf("%s", start);
                printf("Enter end vertex: ");
                scanf("%s", end);
                printf("Enter weight: ");
                scanf("%d", &weight);
                addEdge(&g, start, end, weight);
                break;
            case 3:
                displayGraph(&g);
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void initGraph(Graph *g) {
    g->vertexCount = 0;
    g->edgeCount = 0;

    // Initialize the adjacency matrix to zero
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjacencyMatrix[i][j] = 0;
        }
    }
}

void addVertex(Graph *g, const char *name) {
    if (g->vertexCount >= MAX_VERTICES) {
        printf("Vertex limit reached. Cannot add more vertices.\n");
        return;
    }

    // Check if vertex already exists
    if (getVertexIndex(g, name) != -1) {
        printf("Vertex '%s' already exists!\n", name);
        return;
    }

    // Add vertex
    strcpy(g->vertexNames[g->vertexCount], name);
    g->vertexCount++;
    printf("Vertex '%s' added successfully.\n", name);
}

void addEdge(Graph *g, const char *startVertex, const char *endVertex, int weight) {
    int startIndex = getVertexIndex(g, startVertex);
    int endIndex = getVertexIndex(g, endVertex);

    if (startIndex == -1 || endIndex == -1) {
        printf("One or both vertices do not exist.\n");
        return;
    }

    // Add edge with weight
    g->adjacencyMatrix[startIndex][endIndex] = weight;
    g->edgeCount++;
    printf("Edge added from '%s' to '%s' with weight %d.\n", startVertex, endVertex, weight);
}

void displayGraph(const Graph *g) {
    printf("\nGraph Representation (Adjacency Matrix):\n");
    // Display vertex names
    printf("\t");
    for (int i = 0; i < g->vertexCount; i++) {
        printf("%s\t", g->vertexNames[i]);
    }
    printf("\n");

    // Display adjacency matrix
    for (int i = 0; i < g->vertexCount; i++) {
        printf("%s\t", g->vertexNames[i]);
        for (int j = 0; j < g->vertexCount; j++) {
            printf("%d\t", g->adjacencyMatrix[i][j]);
        }
        printf("\n");
    }
}

int getVertexIndex(const Graph *g, const char *vertexName) {
    for (int i = 0; i < g->vertexCount; i++) {
        if (strcmp(g->vertexNames[i], vertexName) == 0) {
            return i;
        }
    }
    return -1; // Vertex not found
}