//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define V 9
#define E 12

int graph[V][V];
int parent[V];
int visited[V];
int count = 0;
int path[V][V];

void dfs(int v, int parent, int path[V][V])
{
    visited[v] = 1;
    count++;
    path[v][count-1] = parent;
    for (int i = 0; i < V; i++)
        if (graph[v][i] &&!visited[i])
            dfs(i, v, path);
}

void printPath(int v, int parent[V])
{
    if (parent[v] == -1)
        return;
    printPath(parent[v], parent);
    printf("%d ", v);
}

int main()
{
    memset(graph, 0, sizeof(graph));
    memset(parent, -1, sizeof(parent));
    memset(visited, 0, sizeof(visited));
    memset(path, 0, sizeof(path));

    graph[0][1] = 1;
    graph[0][2] = 1;
    graph[0][3] = 1;
    graph[0][4] = 1;
    graph[0][5] = 1;
    graph[1][6] = 1;
    graph[2][7] = 1;
    graph[3][8] = 1;
    graph[4][6] = 1;
    graph[5][7] = 1;
    graph[6][8] = 1;
    graph[7][6] = 1;
    graph[8][7] = 1;

    int source = 0;
    int destination = 8;

    dfs(source, -1, path);

    printf("The path between %d and %d is: ", source, destination);
    printPath(destination, parent);
    printf("\n");

    return 0;
}