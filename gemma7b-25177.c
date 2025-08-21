//Gemma-7B DATASET v1.0 Category: Searching algorithm ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i, j, k, l, m, t, found = 0;
    scanf("Enter the number of nodes:", &n);
    int **graph = (int **)malloc(n * sizeof(int *));
    for(i = 0; i < n; i++)
    {
        graph[i] = (int *)malloc(n * sizeof(int));
    }
    scanf("Enter the edges:", &t);
    for(i = 0; i < t; i++)
    {
        scanf("Enter the edge:", &k);
        scanf("Enter the other edge:", &l);
        graph[k][l] = 1;
    }
    scanf("Enter the search query:", &m);
    for(i = 0; i < m; i++)
    {
        scanf("Enter the search node:", &k);
        search(graph, n, k, &found);
    }
    if(found)
    {
        printf("Node %d found!", k);
    }
    else
    {
        printf("Node %d not found!", k);
    }
    return 0;
}

void search(int **graph, int n, int k, int *found)
{
    int i, j, visited = 0;
    visited = graph[k][0] & 1;
    if(!visited)
    {
        visited = graph[k][0] |= 1;
        for(i = 0; i < n; i++)
        {
            if(graph[k][i] && graph[i][0] & 0)
            {
                search(graph, n, i, found);
            }
        }
        if(visited)
        {
            *found = 1;
        }
    }
}