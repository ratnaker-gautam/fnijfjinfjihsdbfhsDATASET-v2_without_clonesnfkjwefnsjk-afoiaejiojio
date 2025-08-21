//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5

// Function to check if it is safe to assign color to a vertex
bool isSafe(int adj[N][N], int v, int color, int c[])
{
    for (int i = 0; i < N; i++)
    {
        if (adj[v][i] && c[i] == color)
        {
            return false;
        }
    }
    return true;
}

// Function to find minimum number of colors needed to color the graph
int minColors(int adj[N][N])
{
    int c[N];
    for (int i = 0; i < N; i++)
    {
        c[i] = -1;
    }
    int min = 1;
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < min; j++)
        {
            if (isSafe(adj, i, j, c))
            {
                c[i] = j;
                break;
            }
        }
        if (c[i] == -1)
        {
            min++;
        }
    }
    return min;
}

// Driver program
int main()
{
    int adj[N][N] = {{0, 1, 0, 0, 0},
                     {1, 0, 1, 1, 1},
                     {0, 1, 0, 0, 0},
                     {0, 1, 0, 0, 1},
                     {0, 1, 0, 1, 0}};
    printf("Minimum number of colors needed: %d\n", minColors(adj));

    return 0;
}