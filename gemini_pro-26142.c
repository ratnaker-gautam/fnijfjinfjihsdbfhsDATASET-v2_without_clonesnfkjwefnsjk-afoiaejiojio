//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Romeo and Juliet graph coloring problem

// Define the colors
#define RED 1
#define BLUE 2
#define GREEN 3
#define YELLOW 4
#define ORANGE 5
#define PURPLE 6

// Define the graph
int graph[6][6] = {
  {0, 1, 0, 0, 0, 0},
  {1, 0, 1, 0, 0, 0},
  {0, 1, 0, 1, 0, 0},
  {0, 0, 1, 0, 1, 0},
  {0, 0, 0, 1, 0, 1},
  {0, 0, 0, 0, 1, 0}
};

// Define the colors of the vertices
int colors[6] = {0, 0, 0, 0, 0, 0};

// Function to check if a vertex is safe to color with a given color
int isSafe(int v, int color)
{
  for (int i = 0; i < 6; i++)
  {
    if (graph[v][i] && colors[i] == color)
    {
      return 0;
    }
  }
  return 1;
}

// Function to color the graph
int colorGraph(int v)
{
  if (v == 6)
  {
    return 1;
  }

  for (int color = 1; color <= 6; color++)
  {
    if (isSafe(v, color))
    {
      colors[v] = color;

      if (colorGraph(v + 1))
      {
        return 1;
      }

      colors[v] = 0;
    }
  }

  return 0;
}

// Main function
int main()
{
  if (colorGraph(0))
  {
    printf("The graph is colored successfully\n");

    for (int i = 0; i < 6; i++)
    {
      printf("Vertex %d is colored with color %d\n", i, colors[i]);
    }
  }
  else
  {
    printf("The graph cannot be colored\n");
  }

  return 0;
}