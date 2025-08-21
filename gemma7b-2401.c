//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX 100

int main()
{
    int graph[MAX][MAX] = {{0}};
    int n, m, i, j, k, color[MAX], count = 0;

    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    printf("Enter the number of edges: ");
    scanf("%d", &m);

    for (i = 0; i < n; i++)
    {
        color[i] = -1;
    }

    for (i = 0; i < m; i++)
    {
        printf("Enter the two vertices connected by edge %d: ", i + 1);
        scanf("%d %d", &j, &k);
        graph[j][k] = 1;
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (graph[i][j] && color[i] == color[j])
            {
                printf("Error: vertices %d and %d have the same color.\n", i + 1, j + 1);
                exit(1);
            }
        }
    }

    for (i = 0; i < n; i++)
    {
        color[i] = rand() % 5 + 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Vertex %d has color %d.\n", i + 1, color[i]);
    }

    return 0;
}