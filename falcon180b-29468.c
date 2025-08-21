//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 9

int graph[V][V];

void addedge(int v, int w)
{
    graph[v][w] = 1;
    graph[w][v] = 1;
}

void printgraph()
{
    int i, j;

    for (i = 0; i < V; i++)
    {
        for (j = 0; j < V; j++)
        {
            if (graph[i][j] == 1)
                printf("%d -- %d\n", i, j);
        }
    }
}

int main()
{
    int i, j;

    for (i = 0; i < V; i++)
        for (j = 0; j < V; j++)
            graph[i][j] = 0;

    addedge(0, 1);
    addedge(0, 7);
    addedge(1, 2);
    addedge(1, 7);
    addedge(2, 3);
    addedge(2, 5);
    addedge(2, 8);
    addedge(3, 4);
    addedge(3, 5);
    addedge(4, 5);
    addedge(5, 6);
    addedge(6, 7);
    addedge(7, 8);

    printf("The graph representation is:\n");
    printgraph();

    return 0;
}