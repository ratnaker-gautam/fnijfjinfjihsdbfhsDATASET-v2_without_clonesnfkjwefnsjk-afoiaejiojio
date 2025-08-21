//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GENERATIONS 100
#define GRID_SIZE 20

// Define the Game of Life rules
int rule(int state, int neighbors)
{
  if (state == 0 && neighbors == 3)
    return 1;
  else if (state == 1 && (neighbors == 2 || neighbors == 3))
    return 1;
  else
    return 0;
}

int main()
{
  int i, j, g, alive = 0, grid[GRID_SIZE][GRID_SIZE];

  // Initialize the grid
  for (i = 0; i < GRID_SIZE; i++)
    for (j = 0; j < GRID_SIZE; j++)
      grid[i][j] = 0;

  // Seed the random number generator
  srand(time(NULL));

  // Create the initial population
  for (g = 0; g < MAX_GENERATIONS; g++)
  {
    // Randomly assign some cells to be alive
    for (i = 0; i < GRID_SIZE; i++)
      for (j = 0; j < GRID_SIZE; j++)
        if (rand() % 2 == 0)
          grid[i][j] = 1;

    // Iterate over the grid and apply the rules
    for (i = 0; i < GRID_SIZE; i++)
      for (j = 0; j < GRID_SIZE; j++)
        alive = rule(grid[i][j], count_neighbors(grid, i, j));
        grid[i][j] = alive;
  }

  // Print the final grid
  for (i = 0; i < GRID_SIZE; i++)
    for (j = 0; j < GRID_SIZE; j++)
      printf("%d ", grid[i][j]);

  return 0;
}

// Count the number of neighbors of a cell
int count_neighbors(int **grid, int i, int j)
{
  int neighbors = 0;

  // Iterate over the four directions
  for (int r = -1; r <= 1; r++)
    for (int c = -1; c <= 1; c++)
      if (grid[i + r][j + c] == 1)
        neighbors++;

  return neighbors;
}