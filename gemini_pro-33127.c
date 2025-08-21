//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_GENERATIONS 100

int main()
{
  int world[WIDTH][HEIGHT];
  int next_world[WIDTH][HEIGHT];
  int generation = 0;

  // Initialize the world randomly.
  for (int i = 0; i < WIDTH; i++)
  {
    for (int j = 0; j < HEIGHT; j++)
    {
      world[i][j] = rand() % 2;
    }
  }

  // Iterate over the world for a maximum of MAX_GENERATIONS generations.
  while (generation < MAX_GENERATIONS)
  {
    // Calculate the next generation.
    for (int i = 0; i < WIDTH; i++)
    {
      for (int j = 0; j < HEIGHT; j++)
      {
        int num_neighbors = 0;

        // Count the number of living neighbors.
        for (int ii = -1; ii <= 1; ii++)
        {
          for (int jj = -1; jj <= 1; jj++)
          {
            if (ii == 0 && jj == 0)
              continue;

            int x = (i + ii + WIDTH) % WIDTH;
            int y = (j + jj + HEIGHT) % HEIGHT;

            num_neighbors += world[x][y];
          }
        }

        // Apply the rules of the Game of Life.
        if (world[i][j] == 1)
        {
          if (num_neighbors < 2 || num_neighbors > 3)
          {
            next_world[i][j] = 0;
          }
          else
          {
            next_world[i][j] = 1;
          }
        }
        else
        {
          if (num_neighbors == 3)
          {
            next_world[i][j] = 1;
          }
          else
          {
            next_world[i][j] = 0;
          }
        }
      }
    }

    // Copy the next generation to the current generation.
    memcpy(world, next_world, sizeof(world));

    // Increment the generation counter.
    generation++;
  }

  // Print the final state of the world.
  for (int i = 0; i < WIDTH; i++)
  {
    for (int j = 0; j < HEIGHT; j++)
    {
      printf("%d", world[i][j]);
    }
    printf("\n");
  }

  return 0;
}