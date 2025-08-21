//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 5
#define E 6

int graph[V][V];

void addedge(int u, int v)
{
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void dfsutil(int spt, int v, int visited[], int stack[])
{
    visited[v] = true;
    printf("%d ", v);
    stack[++spt] = v;

    int i;
    for (i = 0; i < V; i++)
        if (graph[v][i] &&!visited[i])
            dfsutil(spt, i, visited, stack);
}

void dfs(int start)
{
    bool visited[V] = {false};
    int spt = 0;

    dfsutil(spt, start, visited, (int*)malloc(V * sizeof(int)));
}

int main()
{
    int i, j;

    for (i = 0; i < V; i++)
        for (j = 0; j < V; j++)
            graph[i][j] = 0;

    addedge(0, 1);
    addedge(0, 2);
    addedge(1, 2);
    addedge(2, 0);
    addedge(2, 3);
    addedge(3, 3);

    dfs(2);

    return 0;
}