//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: configurable
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<limits.h>

#define V 9

int graph[V][V] = {{0, 1, 0, 0, 0, 0, 0, 0, 0},
                   {1, 0, 1, 0, 0, 0, 0, 0, 0},
                   {0, 1, 0, 1, 0, 0, 0, 0, 0},
                   {0, 0, 1, 0, 1, 0, 0, 0, 0},
                   {0, 0, 0, 1, 0, 1, 0, 0, 0},
                   {0, 0, 0, 0, 1, 0, 1, 0, 0},
                   {0, 0, 0, 0, 0, 1, 0, 1, 0},
                   {0, 0, 0, 0, 0, 0, 1, 0, 1},
                   {0, 0, 0, 0, 0, 0, 0, 1, 0}};

void printSolution(int color[V])
{
    printf("\nVertex   Color\n");
    for (int v = 0; v < V; v++)
        printf("%d \t\t %d\n", v, color[v]);
}

bool isSafe(int color[V], int v, int c, int x)
{
    int i;

    // check the same color in the adjacent vertices
    for (i = 0; i < V; i++)
        if (graph[v][i] && color[i] == c)
            return false;

    // check the same color in the adjacent vertices of x
    for (i = 0; i < V; i++)
        if (graph[x][i] && color[i] == c)
            return false;

    return true;
}

void backtrack(int color[V], int v, int k)
{
    if (v == k)
    {
        printSolution(color);
        return;
    }

    for (int c = 1; c <= V; c++)
    {
        // check if it is safe to color v with c
        if (isSafe(color, v, c, -1))
        {
            color[v] = c;
            backtrack(color, v + 1, k);
        }
    }
}

void graphColoring(int graph[V][V], int n)
{
    int color[V] = {0};
    backtrack(color, 0, n);
}

int main()
{
    graphColoring(graph, V);
    return 0;
}