//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_COLORS 10
#define INF 999999

int graph[MAX_NODES][MAX_NODES];
int color[MAX_NODES];
int n, m;

void init()
{
    srand(time(NULL));
    for (int i = 0; i < MAX_NODES; i++)
        for (int j = 0; j < MAX_NODES; j++)
            graph[i][j] = rand() % 2;

    n = rand() % MAX_NODES + 1;
    m = rand() % MAX_NODES + 1;

    printf("Graph %d.%d:\n", n, m);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (graph[i][j])
                printf("1 ");
            else
                printf("0 ");
        }
        printf("\n");
    }
}

int color_graph(int v, int c)
{
    if (v == n)
        return 1;

    int i;
    for (i = 0; i < MAX_COLORS; i++)
    {
        if (i!= c &&!color[v])
            break;
    }

    color[v] = i;
    for (int u = 0; u < n; u++)
    {
        if (graph[v][u])
        {
            int k = color_graph(u, i);
            if (k == 0)
            {
                color[v] = 0;
                return 0;
            }
        }
    }

    return 1;
}

int main()
{
    init();

    int max_colors = 0;
    for (int i = 0; i < MAX_COLORS; i++)
    {
        int count = 0;
        for (int j = 0; j < n; j++)
        {
            if (color[j] == i)
                count++;
        }
        if (count > max_colors)
            max_colors = count;
    }

    printf("Max colors used: %d\n", max_colors);

    return 0;
}