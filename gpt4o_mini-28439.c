//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTEX 10
#define INF 99999

typedef struct {
    int adjMatrix[MAX_VERTEX][MAX_VERTEX];
    int numVertices;
} Graph;

// Function prototypes
void initGraph(Graph* g, int vertices);
void addEdge(Graph* g, int src, int dest, int weight);
void printGraph(Graph* g);
void dijkstra(Graph* g, int startVertex);
void funnyGraphExample();

int main() {
    srand(time(0)); // Seed for randomness

    printf("Welcome to the 'Graph of Laughs' Program!\n");
    funnyGraphExample();

    return 0;
}

void funnyGraphExample() {
    Graph g;
    int numVertices = 7; // A lucky number, I promise

    initGraph(&g, numVertices);

    // Adding edges like adding toppings to a pizza!
    addEdge(&g, 0, 1, 4);
    addEdge(&g, 0, 2, 3);
    addEdge(&g, 1, 3, 2);
    addEdge(&g, 1, 4, 5);
    addEdge(&g, 2, 4, 7);
    addEdge(&g, 3, 5, 1);
    addEdge(&g, 4, 5, 6);
    addEdge(&g, 5, 6, 2);

    printf("Graph representation (edges like friendships):\n");
    printGraph(&g);

    printf("Starting the journey through the Graph of Laughs from vertex 0:\n");
    dijkstra(&g, 0);
}

void initGraph(Graph* g, int vertices) {
    g->numVertices = vertices;

    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            g->adjMatrix[i][j] = (i == j) ? 0 : INF; // Nobody likes self-loops anyway
        }
    }
}

void addEdge(Graph* g, int src, int dest, int weight) {
    g->adjMatrix[src][dest] = weight;
    g->adjMatrix[dest][src] = weight; // Because friends are mutual
    printf("Added a friendship between %d and %d with a weight of %d!\n", src, dest, weight);
}

void printGraph(Graph* g) {
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            if (g->adjMatrix[i][j] == INF) {
                printf("∞\t"); // Love is infinite!
            } else {
                printf("%d\t", g->adjMatrix[i][j]);
            }
        }
        printf("\n");
    }
}

void dijkstra(Graph* g, int startVertex) {
    int distance[MAX_VERTEX];
    int visited[MAX_VERTEX] = {0};

    for (int i = 0; i < g->numVertices; i++) {
        distance[i] = INF; // Everyone starts lonely
    }
    distance[startVertex] = 0;

    for (int count = 0; count < g->numVertices - 1; count++) {
        int minDistance = INF, minIndex;

        // Pick the minimum distance vertex
        for (int v = 0; v < g->numVertices; v++) {
            if (!visited[v] && distance[v] < minDistance) {
                minDistance = distance[v];
                minIndex = v;
            }
        }

        // Mark the picked vertex as visited
        visited[minIndex] = 1;

        // Update distances of the adjacent vertices
        for (int v = 0; v < g->numVertices; v++) {
            if (!visited[v] && g->adjMatrix[minIndex][v] && minDistance + g->adjMatrix[minIndex][v] < distance[v]) {
                distance[v] = minDistance + g->adjMatrix[minIndex][v];
            }
        }
    }

    // Display the calculated distances
    printf("Fashionably late, here are the shortest distances from vertex %d:\n", startVertex);
    for (int i = 0; i < g->numVertices; i++) {
        if (distance[i] == INF) {
            printf("Vertex %d: Still searching for love...\n", i);
        } else {
            printf("Vertex %d: %d\n", i, distance[i]);
        }
    }
}