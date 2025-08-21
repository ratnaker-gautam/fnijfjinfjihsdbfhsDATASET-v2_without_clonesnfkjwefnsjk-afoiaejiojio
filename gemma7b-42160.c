//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
  int board[MAX][MAX], i, j, k, x, y;

  // Initialize the board
  for (i = 0; i < MAX; i++)
  {
    for (j = 0; j < MAX; j++)
    {
      board[i][j] = 0;
    }
  }

  // Randomly fill some cells
  for (k = 0; k < 10; k++)
  {
    x = rand() % MAX;
    y = rand() % MAX;
    board[x][y] = 1;
  }

  // Percolation
  for (i = 0; i < MAX; i++)
  {
    for (j = 0; j < MAX; j++)
    {
      if (board[i][j] == 1)
      {
        // Check the four neighbors
        if (board[i-1][j] == 1) board[i][j] = 1;
        if (board[i+1][j] == 1) board[i][j] = 1;
        if (board[i][j-1] == 1) board[i][j] = 1;
        if (board[i][j+1] == 1) board[i][j] = 1;
      }
    }
  }

  // Print the final board
  for (i = 0; i < MAX; i++)
  {
    for (j = 0; j < MAX; j++)
    {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}