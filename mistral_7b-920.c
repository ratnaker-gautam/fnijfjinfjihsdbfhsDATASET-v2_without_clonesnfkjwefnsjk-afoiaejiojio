//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 10 // Number of vertices in the graph
#define M 20 // Number of edges in the graph

// Define the graph as an adjacency matrix
int graph[N][N];

// Function to check if a color can be assigned to a vertex
bool isSafe(int v, int color[], int current_color) {
    for (int i = 0; i < v; i++) {
        if (graph[i][v] != 0 && color[i] == current_color)
            return false;
    }
    return true;
}

// Function to find a safe vertex for coloring
int findSafe(int color[], int n) {
    for (int i = 0; i < n; i++) {
        if (isSafe(i, color, color[i] + 1))
            return i;
    }
    return -1;
}

// Function to color the graph using Greedy Algorithm
void graphColoring(int color[], int n) {
    int current_color = 0;
    for (int i = 0; i < n; i++) {
        if ((color[i] = findSafe(color, n)) == -1) {
            printf("Graph with %d vertices and %d edges is not 3-colorable.\n", n, M);
            return;
        }
        current_color++;
    }
}

// Function to print the colored graph
void printGraph(int color[]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", graph[i][j] != 0 ? color[graph[i][j]] : 0);
        }
        printf("\n");
    }
}

// Initialize the graph with random edges
void initGraph() {
    srand(time(NULL));
    for (int i = 0; i < M; i++) {
        int x = rand() % N;
        int y = rand() % N;
        while (graph[x][y] != 0) {
            x = rand() % N;
            y = rand() % N;
        }
        graph[x][y] = 1;
        graph[y][x] = 1;
    }
}

int main() {
    int color[N];
    int n = N;
    memset(graph, 0, sizeof(graph));
    initGraph();
    clock_t start = clock();
    graphColoring(color, n);
    printGraph(color);
    clock_t end = clock();
    printf("Time taken by the algorithm: %f seconds\n", (float)(end - start) / CLOCKS_PER_SEC);
    return 0;
}