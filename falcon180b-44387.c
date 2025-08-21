//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define N 6

int graph[V][V];
int color[V];
int n, m, k;

void init_graph(void)
{
    int i, j;

    for (i = 0; i < V; i++)
        color[i] = 0;

    for (i = 0; i < V; i++)
        for (j = 0; j < V; j++)
            graph[i][j] = 0;
}

void init_color(void)
{
    int i;

    for (i = 0; i < V; i++)
        color[i] = 0;
}

void init_random_graph(void)
{
    int i, j;

    srand(time(NULL));
    for (i = 0; i < V; i++)
        for (j = 0; j < V; j++)
            graph[i][j] = rand() % 2;
}

void print_graph(void)
{
    int i, j;

    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j] == 1)
                printf(" %d ", color[i]);
            else
                printf(" %d ", 0);
        }
        printf("\n");
    }
}

void dfs(int v, int c)
{
    color[v] = c;
    int i;

    for (i = 0; i < V; i++)
        if (graph[v][i] == 1 && color[i] == 0)
            dfs(i, c + 1);
}

int main(void)
{
    init_graph();
    init_random_graph();

    int i;

    for (i = 0; i < V; i++) {
        if (color[i] == 0) {
            dfs(i, 1);
            k++;
        }
    }

    printf("The minimum number of colors needed is: %d\n", k);

    return 0;
}