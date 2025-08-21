//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_VERTICES 20

// Function to print the colors assigned to vertices
void printSolution(int color[], int V) {
    printf("Solution: ");
    for (int i = 0; i < V; i++)
        printf("%d ", color[i]);
    printf("\n");
}

// A utility function to check if the current color assignment is safe for vertex v
bool isSafe(int graph[MAX_VERTICES][MAX_VERTICES], int color[], int v, int c, int V) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c)
            return false;
    }
    return true;
}

// A recursive utility function to solve the mColoring problem
bool graphColoringUtil(int graph[MAX_VERTICES][MAX_VERTICES], int m, int color[], int v, int V) {
    if (v == V) {
        printSolution(color, V);
        return true;
    }

    for (int c = 1; c <= m; c++) {
        if (isSafe(graph, color, v, c, V)) {
            color[v] = c;

            if (graphColoringUtil(graph, m, color, v + 1, V))
                return true;

            color[v] = 0; // backtrack
        }
    }
    return false;
}

// Function to solve mColoring problem
void graphColoring(int graph[MAX_VERTICES][MAX_VERTICES], int m, int V) {
    int color[MAX_VERTICES];
    for (int i = 0; i < V; i++)
        color[i] = 0;

    if (!graphColoringUtil(graph, m, color, 0, V)) {
        printf("Solution does not exist\n");
    }
}

// Function to create a random graph
void createRandomGraph(int graph[MAX_VERTICES][MAX_VERTICES], int V, int E) {
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            graph[i][j] = 0;

    srand(time(NULL));
    for (int i = 0; i < E; i++) {
        int u = rand() % V;
        int v = rand() % V;
        if (u != v) {
            graph[u][v] = 1;
            graph[v][u] = 1; // Ensure the graph is undirected
        }
    }
}

// Driver program
int main() {
    int V = 5; // Number of vertices
    int E = 6; // Number of edges
    int graph[MAX_VERTICES][MAX_VERTICES];

    createRandomGraph(graph, V, E);

    printf("Generated Random Graph Adjacency Matrix:\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }

    int m = 3; // Number of colors
    graphColoring(graph, m, V);

    return 0;
}