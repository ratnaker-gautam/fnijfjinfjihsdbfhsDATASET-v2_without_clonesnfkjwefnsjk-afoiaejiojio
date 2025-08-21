//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

int main()
{
    int i, j, k, l, n, m, graph[MAX_SIZE][MAX_SIZE], distance[MAX_SIZE], parent[MAX_SIZE];
    char map[MAX_SIZE][MAX_SIZE];

    // Create a graph
    n = 5;
    m = 5;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            graph[i][j] = 0;
        }
    }
    graph[1][2] = 1;
    graph[2][3] = 1;
    graph[2][4] = 1;
    graph[3][4] = 1;

    // Calculate distances and parents
    distance[1] = 0;
    parent[1] = 0;
    for (i = 2; i <= n; i++)
    {
        distance[i] = -1;
        parent[i] = -1;
    }
    distance[2] = 1;
    parent[2] = 1;
    for (i = 3; i <= n; i++)
    {
        distance[i] = distance[i-1] + 1;
        parent[i] = i-1;
    }

    // Draw the map
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            map[i][j] = ' ';
        }
    }
    map[1][2] = 'X';
    map[2][3] = 'X';
    map[2][4] = 'X';
    map[3][4] = 'X';

    // Print the map
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }

    return 0;
}