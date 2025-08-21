//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int n;
    scanf("Enter the number of vertices:", &n);

    // Create a graph
    int **graph = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
    {
        graph[i] = (int *)malloc(n * sizeof(int));
    }

    // Enter the adjacency list
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("Enter the adjacency list:", &graph[i][j]);
        }
    }

    // Calculate the shortest path using Floyd-Warshall algorithm
    int **distance = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
    {
        distance[i] = (int *)malloc(n * sizeof(int));
    }

    floyd_warshall(graph, distance, n);

    // Print the shortest path
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("The shortest path from vertex %d to vertex %d is: %d\n", i, j, distance[i][j]);
        }
    }

    return 0;
}

void floyd_warshall(int **graph, int **distance, int n)
{
    for (int k = 0; k < n; k++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (graph[i][k] && graph[k][j])
                {
                    distance[i][j] =  distance[i][j]  < distance[i][k] + distance[k][j] ? distance[i][j] : distance[i][k] + distance[k][j];
                }
            }
        }
    }
}