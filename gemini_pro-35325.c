//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRAPH_SIZE 100

typedef struct
{
    int vertex;
    int color;
} vertex_t;

typedef struct
{
    int num_vertices;
    vertex_t vertices[GRAPH_SIZE];
} graph_t;

int main()
{
    // Create a graph.
    graph_t graph;
    graph.num_vertices = 0;

    // Add vertices to the graph.
    for (int i = 0; i < GRAPH_SIZE; i++)
    {
        graph.vertices[i].vertex = i;
        graph.vertices[i].color = -1;
    }

    // Color the graph.
    int colors_used[GRAPH_SIZE];
    memset(colors_used, 0, sizeof(colors_used));

    for (int i = 0; i < graph.num_vertices; i++)
    {
        // Check which colors are used by the adjacent vertices.
        int adjacent_colors[GRAPH_SIZE];
        memset(adjacent_colors, 0, sizeof(adjacent_colors));

        for (int j = 0; j < graph.num_vertices; j++)
        {
            if (i == j)
            {
                continue;
            }

            adjacent_colors[graph.vertices[j].color] = 1;
        }

        // Find the first available color.
        int color = 0;
        while (adjacent_colors[color])
        {
            color++;
        }

        // Color the vertex.
        graph.vertices[i].color = color;
        colors_used[color] = 1;
    }

    // Print the graph.
    for (int i = 0; i < graph.num_vertices; i++)
    {
        printf("Vertex %d: Color %d\n", graph.vertices[i].vertex, graph.vertices[i].color);
    }

    // Clean up.
    free(graph.vertices);

    return 0;
}