//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTEX 100
#define MAX_COLOR 10

// Function to print the graph
void printGraph(int graph[MAX_VERTEX][MAX_VERTEX], int n)
{
    printf("Graph:\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

// Function to check if two colors are adjacent
int areAdjacent(int color1, int color2)
{
    if ((color1 & (color2 << 1))!= 0)
    {
        return 1;
    }
    return 0;
}

// Function to generate a random color
int generateRandomColor(int colors[], int n)
{
    int color = 0;
    while (1)
    {
        color = rand() % n;
        if (colors[color] == 0)
        {
            colors[color] = 1;
            break;
        }
    }
    return color;
}

// Function to color the graph using backtracking
int graphColoring(int graph[MAX_VERTEX][MAX_VERTEX], int n, int colors[MAX_COLOR])
{
    int color = generateRandomColor(colors, n);
    if (color == -1)
    {
        return -1;
    }
    for (int i = 0; i < n; i++)
    {
        if (graph[i][color] == 1)
        {
            return -1;
        }
    }
    for (int i = 0; i < n; i++)
    {
        if (graph[color][i] == 1)
        {
            colors[color] = 0;
            int res = graphColoring(graph, n, colors);
            if (res == -1)
            {
                return -1;
            }
        }
    }
    return 1;
}

// Main function
int main()
{
    int graph[MAX_VERTEX][MAX_VERTEX] = {{0, 1, 0, 1},
                                          {1, 0, 1, 0},
                                          {0, 1, 0, 1},
                                          {1, 0, 1, 0}};
    int n = 4;
    int colors[MAX_COLOR] = {0};
    int res = graphColoring(graph, n, colors);
    if (res == 1)
    {
        printf("Graph colored successfully!\n");
    }
    else
    {
        printf("Graph cannot be colored.\n");
    }
    return 0;
}