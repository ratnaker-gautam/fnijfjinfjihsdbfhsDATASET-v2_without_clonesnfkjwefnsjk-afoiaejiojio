//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// Define the number of colors
#define NUM_COLORS 3

// Define the number of vertices
#define NUM_VERTICES 5

// Define the adjacency matrix
int adj_matrix[NUM_VERTICES][NUM_VERTICES] = {
    {0, 1, 1, 0, 0},
    {1, 0, 1, 0, 1},
    {1, 1, 0, 1, 0},
    {0, 0, 1, 0, 1},
    {0, 1, 0, 1, 0}
};

// Define the colors of the vertices
int vertex_colors[NUM_VERTICES];

// Function to check if the graph is colored properly
int is_graph_colored_properly()
{
    int i, j;

    // Iterate over all the vertices
    for (i = 0; i < NUM_VERTICES; i++)
    {
        // Iterate over all the neighbors of the vertex
        for (j = 0; j < NUM_VERTICES; j++)
        {
            // If the vertex and its neighbor are adjacent and have the same color, then the graph is not colored properly
            if (adj_matrix[i][j] == 1 && vertex_colors[i] == vertex_colors[j])
            {
                return 0;
            }
        }
    }

    // If the graph is colored properly, then return 1
    return 1;
}

// Function to print the colors of the vertices
void print_vertex_colors()
{
    int i;

    // Iterate over all the vertices
    for (i = 0; i < NUM_VERTICES; i++)
    {
        // Print the color of the vertex
        printf("Vertex %d: Color %d\n", i, vertex_colors[i]);
    }
}

// Function to color the graph
int color_graph(int vertex_index, int color_index)
{
    int i;

    // Set the color of the vertex
    vertex_colors[vertex_index] = color_index;

    // Iterate over all the neighbors of the vertex
    for (i = 0; i < NUM_VERTICES; i++)
    {
        // If the vertex and its neighbor are adjacent, then color the neighbor with a different color
        if (adj_matrix[vertex_index][i] == 1)
        {
            if (!color_graph(i, (color_index + 1) % NUM_COLORS))
            {
                return 0;
            }
        }
    }

    // If all the neighbors of the vertex are colored properly, then return 1
    return 1;
}

int main()
{
    int i;

    // Color the graph
    if (!color_graph(0, 0))
    {
        printf("The graph cannot be colored properly.\n");
        return 1;
    }

    // Print the colors of the vertices
    print_vertex_colors();

    // Check if the graph is colored properly
    if (is_graph_colored_properly())
    {
        printf("The graph is colored properly.\n");
    }
    else
    {
        printf("The graph is not colored properly.\n");
    }

    return 0;
}