//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int n, m, i, j, x, y;
    scanf("Enter the number of vertices:", &n);
    scanf("Enter the number of edges:", &m);

    // Create a graph
    int **graph = (int *)malloc(n * sizeof(int *));
    for(i = 0; i < n; i++)
    {
        graph[i] = (int *)malloc(n * sizeof(int));
    }

    // Enter the edges
    for(i = 0; i < m; i++)
    {
        scanf("Enter the source vertex:", &x);
        scanf("Enter the destination vertex:", &y);
        graph[x][y] = 1;
    }

    // Find the shortest path using Floyd-Warshall algorithm
    int **distance = (int *)malloc(n * sizeof(int *));
    for(i = 0; i < n; i++)
    {
        distance[i] = (int *)malloc(n * sizeof(int));
    }

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            distance[i][j] = 999;
        }
    }

    distance[0][0] = 0;

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            for(x = 0; x < n; x++)
            {
                for(y = 0; y < n; y++)
                {
                    if(graph[x][y] && distance[x][i] + distance[i][j] < distance[x][j])
                    {
                        distance[x][j] = distance[x][i] + distance[i][j];
                    }
                }
            }
        }
    }

    // Print the shortest path
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            printf("The shortest path between vertices %d and %d is %d.\n", i, j, distance[i][j]);
        }
    }

    free(graph);
    free(distance);

    return 0;
}