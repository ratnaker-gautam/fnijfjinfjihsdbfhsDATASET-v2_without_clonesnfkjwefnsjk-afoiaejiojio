//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENG 255

int main()
{
  // Create a labyrinth of dreams...
  char maze[MAX_LENG][MAX_LENG] = {{
    {'A', 'B', 'C', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'R', 'S', 'T', 'U', 'V', 'W', 'Y', 'Z'},
    {'N', 'A', 'S', 'U', 'R', 'T', 'A', 'N', 'S', 'R', 'T', 'A', 'N', 'S', 'R', 'T', 'A', 'N', 'S', 'R', 'T', 'A'},
    {'R', 'A', 'N', 'S', 'R', 'T', 'A', 'N', 'S', 'R', 'T', 'A', 'N', 'S', 'R', 'T', 'A', 'N', 'S', 'R', 'T'}
  }};

  // Define the goal...
  char goal[MAX_LENG] = "Z";

  // Allocate memory for the route...
  char *route = (char *)malloc(MAX_LENG);

  // Begin the labyrinth traversal...
  find_route(maze, goal, route);

  // Print the route...
  printf("%s\n", route);

  // Free memory...
  free(route);

  return 0;
}

int find_route(char **maze, char *goal, char *route)
{
  // Iterate over the maze...
  for (int i = 0; i < MAX_LENG; i++)
  {
    for (int j = 0; j < MAX_LENG; j++)
    {
      // If the current position is the goal, return...
      if (maze[i][j] == goal[0])
      {
        route[0] = 'A';
        return 1;
      }

      // If the current position is not a wall and the route has not already been found...
      if (maze[i][j] != '#' && route[0] == '\0')
      {
        // Mark the current position as visited...
        route[0] = maze[i][j];

        // Recursively search for the route...
        if (find_route(maze, goal, route) == 1)
        {
          return 1;
        }

        // If the route has not been found, reset the current position...
        route[0] = '\0';
      }
    }
  }

  // If the route has not been found, return 0...
  return 0;
}