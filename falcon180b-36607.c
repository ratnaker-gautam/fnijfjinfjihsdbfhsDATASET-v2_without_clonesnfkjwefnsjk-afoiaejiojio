//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9

int graph[V][V] = {
    {0, 1, 1, 0, 0, 0, 0, 0, 0},
    {1, 0, 1, 0, 0, 0, 0, 0, 0},
    {1, 1, 0, 1, 1, 0, 0, 0, 0},
    {0, 0, 1, 0, 1, 1, 0, 0, 0},
    {0, 0, 1, 1, 0, 1, 1, 0, 0},
    {0, 0, 0, 1, 1, 0, 1, 1, 0},
    {0, 0, 0, 0, 1, 1, 0, 1, 1},
    {0, 0, 0, 0, 0, 1, 1, 1, 1},
    {0, 0, 0, 0, 0, 0, 1, 0, 1}
};

void printSolution(int color[V])
{
    printf("\nVertex   Color\n");
    for (int v = 0; v < V; v++)
        printf("%d %d\n", v, color[v]);
}

int isSafe(int color[V], int v, int c, int x, int y)
{
    if (x == y)
        return 1;

    if (graph[v][x] && color[x] == c && graph[v][y] && color[y] == c)
        return 0;

    if (graph[v][x] && color[x] == c)
        return 0;

    if (graph[v][y] && color[y] == c)
        return 0;

    return 1;
}

void backtrack(int color[V], int v)
{
    if (v == V)
    {
        printSolution(color);
        return;
    }

    for (int c = 1; c <= V; c++)
    {
        if (isSafe(color, v, c, -1, -1))
        {
            color[v] = c;
            backtrack(color, v + 1);
        }
    }
}

int main()
{
    int color[V];
    int start_time = clock();

    srand(time(NULL));
    for (int i = 0; i < V; i++)
        color[i] = rand() % V + 1;

    backtrack(color, 0);

    printf("\nExecution time: %lf seconds\n", (double)(clock() - start_time) / CLOCKS_PER_SEC);

    return 0;
}