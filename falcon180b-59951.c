//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define V 9

int graph[V][V] = { { 0, 1, 0, 0, 0, 0, 0, 0, 0 },
                    { 1, 0, 1, 0, 0, 0, 0, 0, 0 },
                    { 0, 1, 0, 1, 0, 0, 0, 0, 0 },
                    { 0, 0, 1, 0, 1, 0, 0, 0, 0 },
                    { 0, 0, 0, 1, 0, 1, 0, 0, 0 },
                    { 0, 0, 0, 0, 1, 0, 1, 0, 0 },
                    { 0, 0, 0, 0, 0, 1, 0, 1, 0 },
                    { 0, 0, 0, 0, 0, 0, 1, 0, 1 },
                    { 0, 0, 0, 0, 0, 0, 0, 1, 0 } };

int n, m;
int i, j, k, u, v, w, c, d, e, f;

void printSolution(int n, int m, int solution[10])
{
    printf("\n");
    printf("Solution for the Graph Coloring Problem:\n");
    printf("Minimum colors used: %d\n", m);
    printf("Vertex  Color\n");
    for (i = 0; i < n; i++)
    {
        printf("%d  %d\n", i, solution[i]);
    }
}

void backtrack(int n, int m, int graph[V][V], int solution[10], int v, int color)
{
    int i, j;
    color++;
    solution[v] = color;
    v++;
    if (v == n)
    {
        printf("\n");
        printSolution(n, m, solution);
        exit(0);
    }
    for (j = 0; j < n; j++)
    {
        if (graph[v][j] == 1 && solution[j] == -1)
        {
            solution[j] = color;
            backtrack(n, m, graph, solution, j, color);
        }
    }
}

int main()
{
    int solution[10];
    int color = 1;
    printf("\n");
    printf("Graph Coloring Problem:\n");
    printf("Minimum colors used:?\n");
    printf("Vertex  Color\n");
    backtrack(V, V, graph, solution, 0, color);
    return 0;
}