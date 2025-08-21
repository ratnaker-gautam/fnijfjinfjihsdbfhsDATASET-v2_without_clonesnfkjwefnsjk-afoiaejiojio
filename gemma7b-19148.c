//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    // Create a graph
    int graph[5][5] = {{0, 1, 1, 0, 1},
                              {1, 0, 1, 1, 0},
                              {1, 1, 0, 1, 1},
                              {0, 1, 1, 0, 0},
                              {1, 0, 1, 0, 0}};

    // Colour the graph
    int colours[5] = {0, 1, 2, 3, 4};
    graph_colour(graph, colours);

    // Print the coloured graph
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", colours[graph[i][j]]);
        }
        printf("\n");
    }

    return 0;
}

void graph_colour(int **graph, int *colours)
{
    // Calculate the maximum number of colours
    int max_colours = 0;
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            int neighbours = 0;
            for (int k = 0; k < 5; k++)
            {
                if (graph[i][k] && graph[k][j])
                {
                    neighbours++;
                }
            }
            max_colours = fmax(max_colours, neighbours);
        }
    }

    // Assign colours to each vertex
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            colours[graph[i][j]] = graph[i][j] + 1;
        }
    }
}