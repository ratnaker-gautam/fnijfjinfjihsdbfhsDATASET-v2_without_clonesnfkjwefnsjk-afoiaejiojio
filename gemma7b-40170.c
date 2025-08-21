//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_VERTS 50

int graph[MAX_VERTS][MAX_VERTS];
int color[MAX_VERTS];

void graph_init(int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            graph[i][j] = 0;
        }
    }
}

void graph_add_edge(int u, int v)
{
    graph[u][v] = 1;
}

void dfs(int current, int parent)
{
    for (int i = 0; i < MAX_VERTS; i++)
    {
        if (graph[current][i] && color[i] == -1 && i != parent)
        {
            color[i] = color[current] ^ 1;
            dfs(i, current);
        }
    }
}

int main()
{
    graph_init(5);
    graph_add_edge(0, 1);
    graph_add_edge(1, 2);
    graph_add_edge(2, 3);
    graph_add_edge(3, 4);

    for (int i = 0; i < MAX_VERTS; i++)
    {
        color[i] = -1;
    }

    dfs(0, -1);

    for (int i = 0; i < MAX_VERTS; i++)
    {
        printf("Vertex %d has color %d\n", i, color[i]);
    }

    return 0;
}