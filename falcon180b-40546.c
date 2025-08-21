//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define V 9

// A utility function to check if a vertex can be colored with 'color'
int can_color(int graph[V][V], int v, int c, int color)
{
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && graph[v][i] == color)
            return 0;
        if (graph[i][v] && graph[i][v] == color)
            return 0;
    }
    return 1;
}

// A utility function to print the solution
void print_solution(int graph[V][V], int n, int color[V])
{
    printf("Vertex   Color\n");
    for (int v = 0; v < V; v++)
        printf("%d %d\n", v, color[v]);
}

// Recursive function to solve the graph coloring problem using backtracking
void graph_coloring_util(int graph[V][V], int m, int color[V], int v, int k)
{
    // If all vertices are assigned colors, print the solution
    if (v == V) {
        print_solution(graph, V, color);
        return;
    }

    // Try all possible colors for the current vertex
    for (int c = 1; c <= k; c++) {
        // If the color is safe, assign it to the vertex and recur
        if (can_color(graph, v, c, color)) {
            color[v] = c;
            graph_coloring_util(graph, m, color, v + 1, k);
        }
    }
}

// Main function to solve the graph coloring problem
void graph_coloring(int graph[V][V], int m)
{
    // Initialize the color array
    int color[V] = {0};

    // Find the maximum degree of the graph
    int max_degree = 0;
    for (int i = 0; i < V; i++) {
        int degree = 0;
        for (int j = 0; j < V; j++) {
            if (graph[i][j])
                degree++;
        }
        if (degree > max_degree)
            max_degree = degree;
    }

    // Apply Brooks' theorem
    int k = max_degree + 1;

    // Recursive function call
    graph_coloring_util(graph, m, color, 0, k);
}

// Driver program to test above functions
int main()
{
    int graph[V][V] = { { 0, 1, 1, 0, 1, 0, 0, 0, 0 },
                        { 1, 0, 1, 1, 0, 1, 0, 0, 0 },
                        { 1, 1, 0, 1, 1, 0, 0, 0, 1 },
                        { 0, 1, 1, 0, 0, 0, 0, 0, 0 },
                        { 1, 0, 1, 0, 0, 0, 1, 0, 0 },
                        { 1, 1, 0, 0, 0, 1, 0, 1, 0 },
                        { 0, 0, 0, 0, 1, 0, 1, 0, 1 },
                        { 0, 0, 1, 0, 0, 0, 0, 1, 0 },
                        { 0, 0, 0, 1, 0, 0, 1, 0, 0 } };

    int m = 9;
    graph_coloring(graph, m);

    return 0;
}