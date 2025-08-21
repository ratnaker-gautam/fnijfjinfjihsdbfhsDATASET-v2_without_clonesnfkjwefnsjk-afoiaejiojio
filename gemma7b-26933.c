//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int main()
{
    int n, i, j, k, l, m, graph[MAX][MAX], distance[MAX], parent[MAX];
    char name[MAX][MAX];

    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    printf("Enter the number of edges: ");
    scanf("%d", &m);

    for (i = 0; i < n; i++)
    {
        name[i][0] = '\0';
        distance[i] = MAX;
        parent[i] = -1;
    }

    for (i = 0; i < m; i++)
    {
        printf("Enter the source node: ");
        scanf("%d", &k);

        printf("Enter the destination node: ");
        scanf("%d", &l);

        graph[k][l] = 1;
        graph[l][k] = 1;
    }

    dijkstra(n, graph, distance, parent);

    printf("The shortest path is: ");
    for (i = 0; i < n; i++)
    {
        printf("%s ", name[i]);
    }

    return 0;
}

void dijkstra(int n, int graph[MAX][MAX], int distance[MAX], int parent[MAX])
{
    int minDistance = MAX, currentNode = 0, visited[MAX] = {0};

    distance[currentNode] = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (graph[currentNode][j] && distance[j] > distance[currentNode] + 1)
            {
                distance[j] = distance[currentNode] + 1;
                parent[j] = currentNode;
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (distance[i] != MAX)
        {
            visited[i] = 1;
        }
    }

    while (!visited[n - 1])
    {
        int minDistance = MAX, currentNode = -1;

        for (int i = 0; i < n; i++)
        {
            if (!visited[i] && distance[i] < minDistance)
            {
                minDistance = distance[i];
                currentNode = i;
            }
        }

        visited[currentNode] = 1;
    }
}