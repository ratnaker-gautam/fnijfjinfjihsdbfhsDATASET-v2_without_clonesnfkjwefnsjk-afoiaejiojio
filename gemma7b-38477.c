//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void main()
{
    int i, j, k, n, m, graph[MAX][MAX], distance[MAX], parent[MAX];
    printf("Enter the number of nodes: ");
    scanf("%d", &n);
    printf("Enter the number of edges: ");
    scanf("%d", &m);

    graph[MAX][MAX] = 0;
    distance[MAX] = 0;
    parent[MAX] = 0;

    for (i = 0; i < n; i++)
    {
        distance[i] = MAX;
    }

    distance[0] = 0;

    for (i = 0; i < m; i++)
    {
        printf("Enter the source node: ");
        scanf("%d", &k);
        printf("Enter the destination node: ");
        scanf("%d", &j);

        graph[k][j] = 1;
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (graph[i][j] == 1 && distance[i] + 1 < distance[j])
            {
                distance[j] = distance[i] + 1;
                parent[j] = i;
            }
        }
    }

    printf("The shortest path is: ");

    for (i = 0; i < n; i++)
    {
        printf("%d ", distance[i]);
    }

    printf("\n");

    return 0;
}