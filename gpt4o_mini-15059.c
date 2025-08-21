//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100
#define INF 99999

typedef struct Graph {
    int vertices;
    int adjMatrix[MAX_VERTICES][MAX_VERTICES];
} Graph;

// Function to initialize the graph
void initGraph(Graph* g, int vertices) {
    g->vertices = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (i == j) {
                g->adjMatrix[i][j] = 0; // No cost to reach from a vertex to itself
            } else {
                g->adjMatrix[i][j] = INF; // Initially set all distances to infinity
            }
        }
    }
}

// Function to add an edge
void addEdge(Graph* g, int startVertex, int endVertex, int weight) {
    g->adjMatrix[startVertex][endVertex] = weight;
    g->adjMatrix[endVertex][startVertex] = weight; // Undirected graph
}

// Function to print the adjacency matrix
void printGraph(Graph* g) {
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < g->vertices; i++) {
        for (int j = 0; j < g->vertices; j++) {
            if (g->adjMatrix[i][j] == INF) {
                printf("INF\t");
            } else {
                printf("%d\t", g->adjMatrix[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to perform Dijkstra's algorithm
void dijkstra(Graph* g, int startVertex) {
    int distance[MAX_VERTICES];
    int visited[MAX_VERTICES];
    for (int i = 0; i < g->vertices; i++) {
        distance[i] = INF; // Initialize distances to infinity
        visited[i] = 0;    // No vertices visited yet
    }
    distance[startVertex] = 0; // Distance to start vertex is 0

    for (int count = 0; count < g->vertices - 1; count++) {
        int minDistance = INF;
        int minVertex = -1;

        for (int v = 0; v < g->vertices; v++) {
            if (!visited[v] && distance[v] < minDistance) {
                minDistance = distance[v];
                minVertex = v;
            }
        }

        visited[minVertex] = 1; // Mark the vertex as visited

        for (int v = 0; v < g->vertices; v++) {
            if (!visited[v] && g->adjMatrix[minVertex][v] != INF && 
                distance[minVertex] + g->adjMatrix[minVertex][v] < distance[v]) {
                distance[v] = distance[minVertex] + g->adjMatrix[minVertex][v];
            }
        }
    }

    printf("Vertex\tDistance from Source\n");
    for (int i = 0; i < g->vertices; i++) {
        printf("%d\t%d\n", i, distance[i]);
    }
}

// Main function
int main() {
    Graph g;
    int vertices = 5;

    // Initialize the graph
    initGraph(&g, vertices);
    
    // Add edges
    addEdge(&g, 0, 1, 10);
    addEdge(&g, 0, 4, 5);
    addEdge(&g, 1, 2, 1);
    addEdge(&g, 1, 4, 2);
    addEdge(&g, 2, 3, 4);
    addEdge(&g, 3, 0, 7);
    addEdge(&g, 4, 1, 3);
    addEdge(&g, 4, 2, 9);
    addEdge(&g, 4, 3, 2);

    // Print the graph
    printGraph(&g);

    // Run Dijkstra's algorithm from vertex 0
    dijkstra(&g, 0);

    return 0;
}