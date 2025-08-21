//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int n;
    scanf("Enter the number of vertices:", &n);

    int **graph = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
    {
        graph[i] = (int *)malloc(n * sizeof(int));
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            graph[i][j] = 0;
        }
    }

    int edges;
    scanf("Enter the number of edges:", &edges);

    for (int i = 0; i < edges; i++)
    {
        int u, v;
        scanf("Enter the vertices of the edge:", &u, &v);
        graph[u][v] = 1;
    }

    int *distance = (int *)malloc(n * sizeof(int));
    distance[0] = 0;

    for (int i = 1; i < n; i++)
    {
        distance[i] = -1;
    }

    int i = 0;
    while (distance[i] == -1)
    {
        for (int j = 0; j < n; j++)
        {
            if (distance[j] != -1 && graph[i][j] && distance[i] + 1 > distance[j])
            {
                distance[j] = distance[i] + 1;
            }
        }
        i++;
    }

    for (int i = 0; i < n; i++)
    {
        printf("The distance of vertex %d from vertex 0 is %d\n", i, distance[i]);
    }

    free(graph);
    free(distance);

    return 0;
}