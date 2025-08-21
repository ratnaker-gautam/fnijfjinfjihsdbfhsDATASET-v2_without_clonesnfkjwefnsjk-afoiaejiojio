//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX 50
#define INF 9999

// Structure to represent a graph
typedef struct {
    int adjMatrix[MAX_VERTEX][MAX_VERTEX];
    char vertices[MAX_VERTEX][100];
    int numVertices;
} Graph;

// Function to initialize the graph
void initGraph(Graph *g) {
    g->numVertices = 0;
    for (int i = 0; i < MAX_VERTEX; i++) {
        for (int j = 0; j < MAX_VERTEX; j++) {
            g->adjMatrix[i][j] = (i == j) ? 0 : INF;
        }
    }
}

// Function to add a vertex to the graph
void addVertex(Graph *g, char *name) {
    if (g->numVertices < MAX_VERTEX) {
        strcpy(g->vertices[g->numVertices], name);
        g->numVertices++;
    } else {
        printf("Graph is full, cannot add more vertices.\n");
    }
}

// Function to add an edge to the graph
void addEdge(Graph *g, int start, int end, int weight) {
    if (start >= 0 && start < g->numVertices && end >= 0 && end < g->numVertices) {
        g->adjMatrix[start][end] = weight;
        g->adjMatrix[end][start] = weight; // For undirected graph
    } else {
        printf("Invalid vertices for the edge.\n");
    }
}

// Function to display the graph's adjacency matrix
void printGraph(Graph *g) {
    printf("\nGraph Adjacency Matrix:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            if (g->adjMatrix[i][j] == INF)
                printf("INF\t");
            else
                printf("%d\t", g->adjMatrix[i][j]);
        }
        printf("\n");
    }

    printf("\nVertices in the graph:\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("%d - %s\n", i, g->vertices[i]);
    }
}

// Function to perform Dijkstra's algorithm from a given start vertex
void dijkstra(Graph *g, int start) {
    int dist[MAX_VERTEX], visited[MAX_VERTEX];
    for (int i = 0; i < g->numVertices; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }
    dist[start] = 0;

    for (int count = 0; count < g->numVertices - 1; count++) {
        int u = -1;

        for (int i = 0; i < g->numVertices; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        visited[u] = 1;

        for (int v = 0; v < g->numVertices; v++) {
            if (!visited[v] && g->adjMatrix[u][v] != INF) {
                if (dist[u] + g->adjMatrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + g->adjMatrix[u][v];
                }
            }
        }
    }

    // Print the distance from the start vertex
    printf("\nShortest distances from %s:\n", g->vertices[start]);
    for (int i = 0; i < g->numVertices; i++) {
        if (dist[i] != INF) {
            printf("To %s: %d\n", g->vertices[i], dist[i]);
        } else {
            printf("To %s: INF\n", g->vertices[i]);
        }
    }
}

int main() {
    Graph g;
    initGraph(&g);

    // The Characters of the story
    addVertex(&g, "Romeo");
    addVertex(&g, "Juliet");
    addVertex(&g, "Mercutio");
    addVertex(&g, "Tybalt");
    addVertex(&g, "Friar Lawrence");
    addVertex(&g, "Paris");

    // The relationships
    addEdge(&g, 0, 1, 5); // Romeo to Juliet
    addEdge(&g, 0, 2, 2); // Romeo to Mercutio
    addEdge(&g, 1, 2, 4); // Juliet to Mercutio
    addEdge(&g, 0, 3, 3); // Romeo to Tybalt
    addEdge(&g, 1, 4, 7); // Juliet to Friar Laurence
    addEdge(&g, 1, 5, 8); // Juliet to Paris
    addEdge(&g, 3, 2, 1); // Tybalt to Mercutio
    addEdge(&g, 3, 5, 6); // Tybalt to Paris

    printGraph(&g);

    // Finding shortest paths from Romeo
    dijkstra(&g, 0); // Starting with Romeo (index 0)

    return 0;
}