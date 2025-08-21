//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define MAX_Vertices 10

int main()
{
    int graph[MAX_Vertices][MAX_Vertices] = {{0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
    {1, 0, 1, 1, 0, 0, 0, 0, 0, 0},
    {1, 1, 0, 1, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 0, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 0, 1, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}
    };

    int color[MAX_Vertices] = {0};

    // Iterative DFS to color the graph
    for (int i = 0; i < MAX_Vertices; i++)
    {
        if (color[i] == 0)
        {
            dfs(graph, color, i);
        }
    }

    // Print the colored graph
    for (int i = 0; i < MAX_Vertices; i++)
    {
        printf("Vertex %d has color %d\n", i, color[i]);
    }

    return 0;
}

void dfs(int graph[MAX_Vertices][MAX_Vertices], int color[MAX_Vertices], int current)
{
    for (int i = 0; i < MAX_Vertices; i++)
    {
        if (graph[current][i] && color[i] == 0)
        {
            color[i] = 3 - color[current];
            dfs(graph, color, i);
        }
    }
}