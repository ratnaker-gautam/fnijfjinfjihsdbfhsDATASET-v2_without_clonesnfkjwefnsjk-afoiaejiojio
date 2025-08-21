//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_VERTICES 1000
#define MAX_COLORS 7

// Function to print the solution
void printSolution(int V, int graph[V][V], int color[V])
{
    printf("\nVertex   Color\n");
    for (int i = 0; i < V; i++) {
        printf("%d %d\n", i, color[i]);
    }
}

// Function to check if a given color can be assigned to a vertex
int isSafe(int V, int graph[V][V], int color[V], int v, int c)
{
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c)
            return 0;
    }
    return 1;
}

// Function to assign colors to vertices
void colorVertices(int V, int graph[V][V], int color[V], int v)
{
    int c = 1;
    while (c <= MAX_COLORS &&!isSafe(V, graph, color, v, c))
        c++;
    color[v] = c;
}

// Function to initialize the graph
void initGraph(int V, int graph[V][V])
{
    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            graph[i][j] = 1;
        }
    }
}

// Function to generate a random graph
void generateGraph(int V, int graph[V][V])
{
    srand(time(NULL));
    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            graph[i][j] = rand() % 2;
        }
    }
}

// Function to perform backtracking
void backtrack(int V, int graph[V][V], int color[V], int v)
{
    int c;
    for (c = 0; c <= MAX_COLORS; c++) {
        if (isSafe(V, graph, color, v, c)) {
            color[v] = c;
            break;
        }
    }
    if (c > MAX_COLORS) {
        printf("Solution does not exist\n");
        exit(0);
    }
    int k;
    for (k = 0; k < V; k++) {
        if (graph[v][k] && color[k] == 0 &&!isSafe(V, graph, color, k, color[v])) {
            color[k] = color[v];
            backtrack(V, graph, color, k);
        }
    }
}

// Main function
int main()
{
    int V, E, i, j, w;
    printf("Enter the number of vertices: ");
    scanf("%d", &V);
    printf("Enter the number of edges: ");
    scanf("%d", &E);
    int graph[V][V];
    initGraph(V, graph);
    printf("Enter the edges:\n");
    for (i = 0; i < E; i++) {
        scanf("%d %d", &i, &j);
        graph[i][j] = 1;
    }
    int color[V];
    for (i = 0; i < V; i++) {
        color[i] = 0;
    }
    backtrack(V, graph, color, 0);
    printSolution(V, graph, color);
    return 0;
}