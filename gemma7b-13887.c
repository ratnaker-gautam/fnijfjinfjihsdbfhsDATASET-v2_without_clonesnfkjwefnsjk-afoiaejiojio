//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int graph[MAX][MAX];
int color[MAX];
int visited[MAX];

void dfs(int i)
{
    visited[i] = 1;
    for (int j = 0; j < MAX; j++)
    {
        if (graph[i][j] && !visited[j])
        {
            color[j] = color[i];
            dfs(j);
        }
    }
}

int main()
{
    int i, j, k;

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            graph[i][j] = 0;
        }
    }

    graph[0][1] = graph[1][2] = graph[2][0] = 1;
    graph[0][2] = graph[1][0] = graph[2][1] = 1;

    for (i = 0; i < MAX; i++)
    {
        visited[i] = 0;
    }

    dfs(0);

    for (i = 0; i < MAX; i++)
    {
        printf("Node %d has color %d\n", i, color[i]);
    }

    return 0;
}