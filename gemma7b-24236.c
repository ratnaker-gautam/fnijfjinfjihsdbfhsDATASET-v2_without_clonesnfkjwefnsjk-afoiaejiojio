//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

int main()
{
    int i, j, k, l, m, n, t, graph[MAX][MAX], visited[MAX], distance[MAX];
    char map[MAX][MAX];

    // Create a graph
    graph[0][1] = 1;
    graph[0][2] = 1;
    graph[1][2] = 1;
    graph[1][3] = 1;
    graph[2][4] = 1;
    graph[3][4] = 1;
    graph[3][5] = 1;
    graph[4][6] = 1;
    graph[5][6] = 1;
    graph[6][7] = 1;
    graph[7][8] = 1;
    graph[8][9] = 1;

    // Mark visited nodes
    visited[0] = 1;
    visited[1] = 1;
    visited[2] = 1;
    visited[3] = 1;

    // Calculate distances
    distance[0] = 0;
    distance[1] = 1;
    distance[2] = 2;
    distance[3] = 3;
    distance[4] = 4;
    distance[5] = 5;
    distance[6] = 6;
    distance[7] = 7;
    distance[8] = 8;
    distance[9] = 9;

    // Draw the map
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            map[i][j] = ' ';
        }
    }

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (graph[i][j] && visited[i] && visited[j])
            {
                map[i][j] = '*';
            }
        }
    }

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