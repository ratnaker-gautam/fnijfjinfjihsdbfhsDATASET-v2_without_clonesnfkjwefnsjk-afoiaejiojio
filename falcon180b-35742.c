//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define C 4

// A utility function to check if assignment of colors is safe
int isSafe(int graph[V][V], int v, int c, int M[V][V])
{
    int i, j;

    // Check if the color is safe for this vertex
    for (i = 0; i < V; i++)
        if (graph[v][i] && graph[i][v] && M[i][c] == 1)
            return 0;

    // Check if the color is safe for the neighbors of this vertex
    for (i = 0; i < V; i++)
        if (graph[v][i] && M[i][c] == 1)
            for (j = 0; j < V; j++)
                if (graph[i][j] && M[j][c] == 1)
                    return 0;

    return 1;
}

// A utility function to print the solution
void printSolution(int graph[V][V], int M[V][V])
{
    int i, j;

    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++)
            printf("%d ", M[i][j]);
        printf("\n");
    }
}

// A recursive function used by backtracking
void graphColoringUtil(int graph[V][V], int M[V][V], int v, int c, int k)
{
    // Base Case: all vertices have been assigned colors
    if (k == V) {
        printSolution(graph, M);
        return;
    }

    // Try all possible colors from 1 to C
    for (int c = 1; c <= C; c++) {
        // Check if the assignment of this color is safe
        if (isSafe(graph, v, c, M)) {
            // Assign this color to the current vertex
            M[v][c] = 1;

            // Recur for the next vertex and color
            graphColoringUtil(graph, M, v + 1, 1, k + 1);
        }
    }
}

// The main function that implements the backtracking algorithm
void graphColoring(int graph[V][V])
{
    int M[V][V];

    // Initialize the solution matrix
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            M[i][j] = 0;

    // Call the recursive function to solve the problem
    graphColoringUtil(graph, M, 0, 1, 0);
}

// Driver program to test above functions
int main()
{
    int graph[V][V] = { { 0, 1, 1, 0, 0 },
                        { 1, 0, 1, 0, 0 },
                        { 1, 1, 0, 1, 1 },
                        { 0, 0, 1, 0, 0 },
                        { 0, 0, 1, 0, 0 },
                        { 0, 0, 0, 0, 1 },
                        { 0, 0, 0, 0, 1 },
                        { 0, 0, 0, 0, 1 },
                        { 0, 0, 0, 0, 0 } };

    srand(time(NULL));
    int k = rand() % (C - 1) + 1;

    printf("Graph coloring for the given graph using %d colors:\n", k);
    graphColoring(graph);

    return 0;
}