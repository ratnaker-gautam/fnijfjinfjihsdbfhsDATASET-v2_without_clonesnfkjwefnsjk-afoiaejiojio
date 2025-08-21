//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_VERTICES 100
#define INF INT_MAX

typedef struct {
    int vertices[MAX_VERTICES];
    int size;
} VertexList;

typedef struct {
    int graph[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
    VertexList vertexList;
} Graph;

void initializeGraph(Graph *g, int vertices) {
    g->numVertices = vertices;
    g->vertexList.size = vertices;

    for (int i = 0; i < vertices; i++) {
        g->vertexList.vertices[i] = i;
        for (int j = 0; j < vertices; j++) {
            g->graph[i][j] = (i == j) ? 0 : INF;
        }
    }
}

void addEdge(Graph *g, int src, int dest, int weight) {
    if(src < g->numVertices && dest < g->numVertices) {
        g->graph[src][dest] = weight;
        g->graph[dest][src] = weight; // For undirected graph
    } else {
        printf("Error: Invalid vertices!\n");
    }
}

void displayGraph(Graph *g) {
    printf("Graph adjacency matrix:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            if (g->graph[i][j] == INF)
                printf("INF\t");
            else
                printf("%d\t", g->graph[i][j]);
        }
        printf("\n");
    }
}

void dijkstraShortestPath(Graph *g, int startVertex) {
    int distance[MAX_VERTICES];
    int visited[MAX_VERTICES] = {0};

    for (int i = 0; i < g->numVertices; i++) {
        distance[i] = INF;
    }
    distance[startVertex] = 0;

    for (int count = 0; count < g->numVertices - 1; count++) {
        int minDistance = INF;
        int minIndex;

        for (int v = 0; v < g->numVertices; v++) {
            if (visited[v] == 0 && distance[v] <= minDistance) {
                minDistance = distance[v];
                minIndex = v;
            }
        }

        visited[minIndex] = 1;

        for (int v = 0; v < g->numVertices; v++) {
            if (visited[v] == 0 && g->graph[minIndex][v] != INF &&
                distance[minIndex] != INF && 
                distance[minIndex] + g->graph[minIndex][v] < distance[v]) {
                distance[v] = distance[minIndex] + g->graph[minIndex][v];
            }
        }
    }

    printf("Vertex\t\tDistance from Source\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("%d\t\t%d\n", i, distance[i]);
    }
}

void freeGraph(Graph *g) {
    // Placeholder for any clean-up required; not much for arrays in this context
}

int main() {
    Graph g;
    initializeGraph(&g, 5);
    
    // Adding some edges with weights
    addEdge(&g, 0, 1, 10);
    addEdge(&g, 0, 4, 5);
    addEdge(&g, 1, 2, 1);
    addEdge(&g, 1, 3, 2);
    addEdge(&g, 2, 3, 4);
    addEdge(&g, 3, 4, 3);
    addEdge(&g, 4, 1, 3);
    addEdge(&g, 4, 2, 9);
    addEdge(&g, 4, 3, 2);

    // Displaying the graph
    displayGraph(&g);
    
    // Running Dijkstra's algorithm
    dijkstraShortestPath(&g, 0);

    freeGraph(&g);
    
    return 0;
}