//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n;
    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    int **adjList = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
    {
        adjList[i] = (int *)malloc(n * sizeof(int));
    }

    printf("Enter the adjacency list: ");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &adjList[i][j]);
        }
    }

    int distance[n];
    distance[0] = 0;
    for (int i = 1; i < n; i++)
    {
        distance[i] = -1;
    }

    dijkstra(adjList, distance, n);

    printf("The distances are: ");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", distance[i]);
    }

    free(adjList);
    return 0;
}

void dijkstra(int **adjList, int *distance, int n)
{
    int queue[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int distance_min = 1000000;

    for (int i = 0; i < n; i++)
    {
        if (distance[i] == -1)
        {
            distance[i] = distance_min;
        }
    }

    for (int i = 0; i < n; i++)
    {
        int current_distance = distance[i] + 1;
        if (current_distance < distance_min)
        {
            distance_min = current_distance;
            queue[i] = 1;
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (queue[i] == 1)
        {
            distance[i] = distance_min;
        }
    }
}