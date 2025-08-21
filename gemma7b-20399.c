//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DIM 20

int main()
{
  int board[DIM][DIM] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  int i, j, k, l, r, alive = 0, dead = 0;
  srand(time(NULL));

  // Seed the board with random live cells
  for (i = 0; i < DIM; i++)
  {
    for (j = 0; j < DIM; j++)
    {
      board[i][j] = rand() % 2;
    }
  }

  // Simulate game of life for 20 generations
  for (k = 0; k < 20; k++)
  {
    // Calculate number of alive and dead cells
    for (i = 0; i < DIM; i++)
    {
      for (j = 0; j < DIM; j++)
      {
        alive = 0;
        dead = 0;
        // Check neighbors
        for (l = -1; l <= 1; l++)
        {
          for (r = -1; r <= 1; r++)
          {
            if (board[i + l][j + r] == 1)
            {
              alive++;
            }
          }
        }

        // Apply rules of life
        if (board[i][j] == 1 && alive < 2)
        {
          dead++;
        }
        else if (board[i][j] == 0 && alive == 3)
        {
          alive++;
        }

        // Update the board
        board[i][j] = alive - dead;
      }
    }
  }

  // Print the final board
  for (i = 0; i < DIM; i++)
  {
    for (j = 0; j < DIM; j++)
    {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}