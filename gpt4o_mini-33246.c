//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 20
#define INF 999999

typedef struct {
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

void initializeGraph(Graph* g) {
    g->numVertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjacencyMatrix[i][j] = INF;
        }
    }
}

void addVertex(Graph* g) {
    if (g->numVertices < MAX_VERTICES) {
        for (int i = 0; i < g->numVertices; i++) {
            g->adjacencyMatrix[g->numVertices][i] = 0;
            g->adjacencyMatrix[i][g->numVertices] = 0;
        }
        g->numVertices++;
        printf("Hark! A new vertex has been added to the realm. Total vertices: %d\n", g->numVertices);
    } else {
        printf("Alas! The kingdom cannot hold more vertices.\n");
    }
}

void addEdge(Graph* g, int src, int dest, int weight) {
    if (src >= 0 && src < g->numVertices && dest >= 0 && dest < g->numVertices) {
        g->adjacencyMatrix[src][dest] = weight;
        g->adjacencyMatrix[dest][src] = weight; // Undirected graph
        printf("A path hath been forged between %d and %d with a weight of %d.\n", src, dest, weight);
    } else {
        printf("Beware! One or both of the specified vertices are not within the kingdom's limits.\n");
    }
}

void displayGraph(Graph* g) {
    printf("The great map of our kingdom is as follows:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            if (g->adjacencyMatrix[i][j] == INF) {
                printf("INF\t");
            } else {
                printf("%d\t", g->adjacencyMatrix[i][j]);
            }
        }
        printf("\n");
    }
}

void dijkstra(Graph* g, int startVertex) {
    int distance[MAX_VERTICES];
    int visited[MAX_VERTICES] = {0};

    for (int i = 0; i < g->numVertices; i++) {
        distance[i] = INF;
    }
    distance[startVertex] = 0;

    for (int i = 0; i < g->numVertices - 1; i++) {
        int minDistance = INF;
        int minVertex;

        for (int j = 0; j < g->numVertices; j++) {
            if (!visited[j] && distance[j] < minDistance) {
                minDistance = distance[j];
                minVertex = j;
            }
        }

        visited[minVertex] = 1;

        for (int j = 0; j < g->numVertices; j++) {
            if (!visited[j] && g->adjacencyMatrix[minVertex][j] != INF) {
                if (distance[minVertex] + g->adjacencyMatrix[minVertex][j] < distance[j]) {
                    distance[j] = distance[minVertex] + g->adjacencyMatrix[minVertex][j];
                }
            }
        }
    }

    printf("The distances from vertex %d to all other realms are as follows:\n", startVertex);
    for (int i = 0; i < g->numVertices; i++) {
        if (distance[i] == INF) {
            printf("To realm %d: INF\n", i);
        } else {
            printf("To realm %d: %d\n", i, distance[i]);
        }
    }
}

int main() {
    Graph g;
    initializeGraph(&g);

    printf("Welcome to the grand Kingdom of Graphlandia!\n");

    addVertex(&g);
    addVertex(&g);
    addVertex(&g);
    addEdge(&g, 0, 1, 5);
    addEdge(&g, 1, 2, 10);
    addEdge(&g, 2, 0, 15);
    
    displayGraph(&g);
    
    int startVertex;
    printf("Choose the starting vertex for your quest (0 to %d): ", g.numVertices - 1);
    scanf("%d", &startVertex);
    
    if (startVertex >= 0 && startVertex < g.numVertices) {
        dijkstra(&g, startVertex);
    } else {
        printf("Alas! That vertex does not exist in our kingdom's map.\n");
    }

    return 0;
}