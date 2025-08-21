//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

int main()
{
    int i, j, k, l, m, n, node_num, edge_num, **graph, adjacency_list, **visited, **parent;
    char **map;

    // Allocate memory for the graph and adjacency list
    graph = (int **)malloc(MAX * sizeof(int *));
    adjacency_list = (int *)malloc(MAX * sizeof(int));
    visited = (int *)malloc(MAX * sizeof(int));
    parent = (int *)malloc(MAX * sizeof(int));

    // Create a map
    map = (char *)malloc(MAX * MAX * sizeof(char));
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            map[i][j] = 'O';
        }
    }

    // Get the number of nodes and edges
    printf("Enter the number of nodes: ");
    scanf("%d", &node_num);

    printf("Enter the number of edges: ");
    scanf("%d", &edge_num);

    // Create the graph
    for (i = 0; i < node_num; i++)
    {
        graph[i] = (int *)malloc(edge_num * sizeof(int));
    }

    for (i = 0; i < edge_num; i++)
    {
        printf("Enter the source node: ");
        scanf("%d", &k);

        printf("Enter the destination node: ");
        scanf("%d", &l);

        graph[k][l] = 1;
    }

    // Traverse the graph
    for (i = 0; i < node_num; i++)
    {
        if (!visited[i])
        {
            visited[i] = 1;
            parent[i] = -1;
            traverse(graph, visited, parent, i);
        }
    }

    // Print the map
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void traverse(int **graph, int **visited, int **parent, int current)
{
    int i, j, next;

    for (i = 0; i < graph[current][0]; i++)
    {
        next = graph[current][i];
        if (!visited[next])
        {
            visited[next] = 1;
            parent[next] = current;
            traverse(graph, visited, parent, next);
        }
    }
}