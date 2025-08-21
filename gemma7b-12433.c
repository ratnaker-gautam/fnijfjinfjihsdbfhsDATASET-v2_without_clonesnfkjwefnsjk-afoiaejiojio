//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

int main()
{
    int **graph = NULL;
    int **visited = NULL;
    int numVertices = 0;

    // Dynamically allocating memory for graph and visited array
    graph = (int **)malloc(MAX * sizeof(int *));
    visited = (int **)malloc(MAX * sizeof(int *));
    for (int i = 0; i < MAX; i++)
    {
        graph[i] = (int *)malloc(MAX * sizeof(int));
        visited[i] = (int *)malloc(MAX * sizeof(int));
    }

    // Getting the number of vertices from the user
    printf("Enter the number of vertices: ");
    scanf("%d", &numVertices);

    // Creating the graph
    printf("Enter the edges (source, destination): ");
    for (int i = 0; i < numVertices; i++)
    {
        int source, destination;
        scanf("%d %d", &source, &destination);
        graph[source][destination] = 1;
    }

    // Performing DFS
    for (int i = 0; i < numVertices; i++)
    {
        if (!visited[i])
        {
            DFS(graph, visited, i);
        }
    }

    // Freeing memory
    for (int i = 0; i < MAX; i++)
    {
        free(graph[i]);
        free(visited[i]);
    }
    free(graph);
    free(visited);

    return 0;
}

void DFS(int **graph, int **visited, int currentVertex)
{
    visited[currentVertex] = 1;

    for (int i = 0; i < MAX; i++)
    {
        if (graph[currentVertex][i] && !visited[i])
        {
            DFS(graph, visited, i);
        }
    }
}