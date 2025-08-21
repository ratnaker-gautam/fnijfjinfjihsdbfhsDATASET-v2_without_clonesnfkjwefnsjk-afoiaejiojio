//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5

// Graph represented as adjacency matrix
int graph[N][N] = {
    {0, 1, 1, 1, 0},
    {1, 0, 1, 0, 1},
    {1, 1, 0, 1, 1},
    {1, 0, 1, 0, 1},
    {0, 1, 1, 1, 0}
};

// Colors represented as integers
int colors[N];

// Function to determine if a color is safe to assign to a vertex
bool is_safe(int v, int color)
{
    for (int i = 0; i < N; i++)
    {
        if (graph[v][i] && colors[i] == color)
        {
            return false;
        }
    }
    return true;
}

// Recursive function to color vertices
bool graph_coloring(int v)
{
    if (v == N)
    {
        return true;
    }

    for (int c = 1; c <= N; c++)
    {
        if (is_safe(v, c))
        {
            colors[v] = c;

            if (graph_coloring(v + 1))
            {
                return true;
            }
        }
    }

    // Backtrack if no valid coloring was found
    colors[v] = 0;
    return false;
}

// Function to print the colored graph
void print_solution()
{
    printf("Graph Coloring Solution:\n");
    for (int i = 0; i < N; i++)
    {
        printf("Vertex %d: Color %d\n", i + 1, colors[i]);
    }
}

int main()
{
    if (graph_coloring(0))
    {
        print_solution();
    }
    else
    {
        printf("No valid coloring found.\n");
    }

    return 0;
}