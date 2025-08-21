//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int main()
{
    int **graph = NULL;
    int **color = NULL;
    int numVertices, numEdges;

    printf("Enter the number of vertices: ");
    scanf("%d", &numVertices);

    printf("Enter the number of edges: ");
    scanf("%d", &numEdges);

    graph = (int**)malloc(numVertices * sizeof(int*));
    for(int i = 0; i < numVertices; i++)
    {
        graph[i] = (int*)malloc(numVertices * sizeof(int));
    }

    color = (int**)malloc(numVertices * sizeof(int*));
    for(int i = 0; i < numVertices; i++)
    {
        color[i] = (int*)malloc(sizeof(int));
    }

    // Create the graph
    for(int i = 0; i < numVertices; i++)
    {
        for(int j = 0; j < numVertices; j++)
        {
            graph[i][j] = 0;
        }
    }

    // Read the edges
    for(int i = 0; i < numEdges; i++)
    {
        int u, v;
        printf("Enter the source vertex: ");
        scanf("%d", &u);

        printf("Enter the destination vertex: ");
        scanf("%d", &v);

        graph[u][v] = 1;
    }

    // Perform DFS and color the vertices
    for(int i = 0; i < numVertices; i++)
    {
        color[i] = -1;
    }

    DFS(graph, color, numVertices);

    // Print the coloring
    for(int i = 0; i < numVertices; i++)
    {
        printf("Vertex %d has color %d\n", i, color[i]);
    }

    return 0;
}

void DFS(int **graph, int **color, int numVertices)
{
    for(int i = 0; i < numVertices; i++)
    {
        if(color[i] == -1)
        {
            color[i] = 0;
            DFS(graph, color, numVertices);

            for(int j = 0; j < numVertices; j++)
            {
                if(graph[i][j] && color[i] == color[j])
                {
                    color[i] = -1;
                }
            }

            color[i] = 1;
        }
    }
}