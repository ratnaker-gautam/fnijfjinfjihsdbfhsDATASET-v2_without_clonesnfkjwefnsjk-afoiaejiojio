//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100
#define INF 999999

typedef struct {
    char name[30];
} Vertex;

typedef struct {
    int matrix[MAX_VERTICES][MAX_VERTICES];
    Vertex vertices[MAX_VERTICES];
    int numVertices;
} Graph;

void initGraph(Graph* g) {
    g->numVertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->matrix[i][j] = (i == j) ? 0 : INF;
        }
    }
}

int addVertex(Graph* g, const char* name) {
    if (g->numVertices >= MAX_VERTICES) {
        return -1;
    }
    strncpy(g->vertices[g->numVertices].name, name, 30);
    g->numVertices++;
    return g->numVertices - 1;
}

void addEdge(Graph* g, int src, int dest, int weight) {
    if (src >= g->numVertices || dest >= g->numVertices) {
        printf("Error: Vertex does not exist.\n");
        return;
    }
    g->matrix[src][dest] = weight;
}

void printGraph(const Graph* g) {
    printf("Graph Adjacency Matrix:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            if (g->matrix[i][j] == INF) {
                printf("%7s ", "INF");
            } else {
                printf("%7d ", g->matrix[i][j]);
            }
        }
        printf("\n");
    }
    printf("\nVertices List:\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("Vertex %d: %s\n", i, g->vertices[i].name);
    }
}

void dijkstra(const Graph* g, int start) {
    int dist[MAX_VERTICES];
    int visited[MAX_VERTICES] = {0};
    for (int i = 0; i < g->numVertices; i++) {
        dist[i] = g->matrix[start][i];
    }
    visited[start] = 1;

    for (int count = 0; count < g->numVertices - 1; count++) {
        int minIndex = -1, minValue = INF;
        for (int v = 0; v < g->numVertices; v++) {
            if (!visited[v] && dist[v] < minValue) {
                minValue = dist[v];
                minIndex = v;
            }
        }
        if (minIndex == -1) {
            break; // All reachable vertices are visited
        }
        visited[minIndex] = 1;

        for (int v = 0; v < g->numVertices; v++) {
            if (!visited[v] && g->matrix[minIndex][v] != INF && 
                dist[minIndex] + g->matrix[minIndex][v] < dist[v]) {
                dist[v] = dist[minIndex] + g->matrix[minIndex][v];
            }
        }
    }

    printf("Dijkstra's shortest path from %s:\n", g->vertices[start].name);
    for (int i = 0; i < g->numVertices; i++) {
        if (dist[i] == INF) {
            printf("Distance to %s: INF\n", g->vertices[i].name);
        } else {
            printf("Distance to %s: %d\n", g->vertices[i].name, dist[i]);
        }
    }
}

int main() {
    Graph g;
    initGraph(&g);

    int vA = addVertex(&g, "A");
    int vB = addVertex(&g, "B");
    int vC = addVertex(&g, "C");
    int vD = addVertex(&g, "D");
    int vE = addVertex(&g, "E");

    addEdge(&g, vA, vB, 10);
    addEdge(&g, vA, vC, 5);
    addEdge(&g, vB, vC, 2);
    addEdge(&g, vB, vD, 1);
    addEdge(&g, vC, vB, 3);
    addEdge(&g, vC, vD, 9);
    addEdge(&g, vC, vE, 2);
    addEdge(&g, vD, vE, 4);
    addEdge(&g, vE, vD, 6);

    printGraph(&g);
    
    dijkstra(&g, vA);

    return 0;
}