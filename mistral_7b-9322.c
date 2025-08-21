//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: retro
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 10

// Define the structure for the graph
typedef struct Graph {
    int vertices;
    int **adj_matrix;
} Graph;

// Function to create a new graph with given number of vertices
Graph *createGraph(int vertices) {
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    graph->vertices = vertices;
    graph->adj_matrix = (int **)malloc(vertices * sizeof(int *));

    for (int i = 0; i < vertices; i++) {
        graph->adj_matrix[i] = (int *)calloc(vertices, sizeof(int));
    }

    return graph;
}

// Function to add an edge between two vertices
void addEdge(Graph *graph, int src, int dest) {
    graph->adj_matrix[src][dest] = 1;
    graph->adj_matrix[dest][src] = 1;
}

// Function to perform depth-first search traversal starting from a vertex
void depthFirstSearch(Graph *graph, int src, bool *visited) {
    visited[src] = true;
    printf("%d ", src);

    for (int i = 0; i < graph->vertices; i++) {
        if (graph->adj_matrix[src][i] && !visited[i]) {
            depthFirstSearch(graph, i, visited);
        }
    }
}

// Function to print the adjacency matrix of the graph
void printGraph(Graph *graph) {
    printf("\nAdjacency Matrix:\n");

    for (int i = 0; i < graph->vertices; i++) {
        for (int j = 0; j < graph->vertices; j++) {
            printf("%d ", graph->adj_matrix[i][j]);
        }
        printf("\n");
    }
}

// Main function to test the graph creation and depth-first search
int main() {
    srand(time(NULL));

    Graph *graph = createGraph(5);

    printf("Enter edges (u, v):\n");

    for (int i = 0; i < 5; i++) {
        int u = rand() % 5;
        int v = rand() % 5;
        addEdge(graph, u, v);
        printf("Added edge %d -- %d\n", u, v);
    }

    printGraph(graph);

    bool *visited = (bool *)calloc(graph->vertices, sizeof(bool));

    printf("\nDepth-First Search traversal starting from vertex 0: ");
    depthFirstSearch(graph, 0, visited);

    free(visited);
    freeGraph(graph);

    return 0;
}

// Function to free the graph memory
void freeGraph(Graph *graph) {
    for (int i = 0; i < graph->vertices; i++) {
        free(graph->adj_matrix[i]);
    }
    free(graph->adj_matrix);
    free(graph);
}