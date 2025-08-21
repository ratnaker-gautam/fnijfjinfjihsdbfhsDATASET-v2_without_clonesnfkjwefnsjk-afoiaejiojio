//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NODES 10
#define EDGES 15

int graph[NODES][NODES];
int visited[NODES];
int path[NODES];

void createGraph()
{
    int i, j, k;
    for (i = 0; i < NODES; i++)
    {
        for (j = 0; j < NODES; j++)
        {
            graph[i][j] = 0;
        }
    }

    srand(time(NULL));
    for (i = 0; i < EDGES; i++)
    {
        int from, to;
        from = rand() % NODES;
        to = rand() % NODES;
        while (graph[from][to]!= 0)
        {
            from = rand() % NODES;
            to = rand() % NODES;
        }
        graph[from][to] = 1;
        graph[to][from] = 1;
    }
}

void printGraph()
{
    int i, j;
    for (i = 0; i < NODES; i++)
    {
        for (j = 0; j < NODES; j++)
        {
            if (graph[i][j] == 1)
            {
                printf("1 ");
            }
            else
            {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

void dfs(int start)
{
    int i, u, v;
    visited[start] = 1;
    path[0] = start;

    for (i = 1; i < NODES; i++)
    {
        u = -1;
        v = -1;
        for (int j = 0; j < NODES; j++)
        {
            if (graph[path[i - 1]][j] == 1 && visited[j] == 0)
            {
                if (u == -1)
                {
                    u = j;
                }
            }
        }

        if (u!= -1)
        {
            v = path[i - 1];
            path[i] = u;
            visited[u] = 1;
        }
        else
        {
            path[i] = v;
        }
    }
}

int main()
{
    int source, destination;
    createGraph();
    printGraph();

    printf("Enter the source node: ");
    scanf("%d", &source);

    printf("Enter the destination node: ");
    scanf("%d", &destination);

    dfs(source);

    printf("Path from %d to %d: ", source, destination);
    for (int i = 0; i < NODES; i++)
    {
        if (path[i] == destination)
        {
            printf("%d ", path[i]);
            break;
        }
    }

    return 0;
}