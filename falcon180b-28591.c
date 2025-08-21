//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

void knapSack(int W, int wt[], int val[], int n)
{
    int i, w;
    for (i = 0; i <= n; i++)
    {
        w = W - wt[i];
        if (w >= 0)
        {
            printf("%d ", val[i]);
        }
    }
}

void activitySelection(int start[], int finish[], int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        int min = start[i];
        for (j = i + 1; j < n; j++)
        {
            if (finish[j] < min)
            {
                min = finish[j];
            }
        }
        printf("%d ", min);
    }
}

int minCost(int cost[], int n)
{
    int i, min = cost[0];
    for (i = 1; i < n; i++)
    {
        if (cost[i] < min)
        {
            min = cost[i];
        }
    }
    return min;
}

void minSpanTree(int graph[10][10], int n)
{
    int i, j, min;
    for (i = 0; i < n; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (graph[i][j]!= 0)
            {
                printf("%d - %d : %d\n", i, j, graph[i][j]);
            }
        }
    }
}

int main()
{
    int graph[10][10] = {{0, 2, 0, 6, 0},
                        {2, 0, 3, 8, 5},
                        {0, 3, 0, 0, 7},
                        {6, 8, 0, 0, 9},
                        {0, 5, 7, 9, 0}};
    int n = 5;
    printf("Minimum Spanning Tree:\n");
    minSpanTree(graph, n);
    printf("\n");
    printf("Minimum Cost: %d\n", minCost(graph[0], n));
    return 0;
}