//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define PERCOLATION_SIZE 10

int main()
{
  int board[BOARD_SIZE][PERCOLATION_SIZE] = {{0}};
  int i, j, x, y;
  int seed = time(NULL);
  srand(seed);

  // Fill the board randomly
  for (i = 0; i < BOARD_SIZE; i++)
  {
    for (j = 0; j < PERCOLATION_SIZE; j++)
    {
      board[i][j] = rand() % 2;
    }
  }

  // Simulate percolations
  for (x = 0; x < BOARD_SIZE; x++)
  {
    for (y = 0; y < PERCOLATION_SIZE; y++)
    {
      if (board[x][y] == 1)
      {
        // Check if the cell is connected to the top
        if (board[x][0] == 1)
        {
          board[x][y] = 2;
        }
        // Check if the cell is connected to the left
        if (board[0][y] == 1)
        {
          board[x][y] = 2;
        }
      }
    }
  }

  // Print the board
  for (i = 0; i < BOARD_SIZE; i++)
  {
    for (j = 0; j < PERCOLATION_SIZE; j++)
    {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}