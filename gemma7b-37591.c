//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

int main()
{
  int board[9][9] = {{0, 0, 0, 5, 2, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 3, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 4},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
  };

  int i, j, k;
  for (i = 0; i < 9; i++)
  {
    for (j = 0; j < 9; j++)
    {
      if (board[i][j] == 0)
      {
        for (k = 0; k < 9; k++)
        {
          if (board[k][j] == 0 && i != k)
          {
            board[k][j] = 2;
          }
        }
      }
    }
  }

  for (i = 0; i < 9; i++)
  {
    for (j = 0; j < 9; j++)
    {
      if (board[i][j] == 2)
      {
        board[i][j] = 3;
      }
    }
  }

  for (i = 0; i < 9; i++)
  {
    for (j = 0; j < 9; j++)
    {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}