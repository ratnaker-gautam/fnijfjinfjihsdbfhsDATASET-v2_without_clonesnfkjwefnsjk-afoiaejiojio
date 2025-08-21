//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

void surreal_breakout(int **board, int width, int height)
{

  for (int row = 0; row < height; row++)
  {
    for (int col = 0; col < width; col++)
    {
      if (board[row][col] == 0)
      {
        board[row][col] = -1;
      }
    }
  }

  for (int row = 0; row < height; row++)
  {
    for (int col = 0; col < width; col++)
    {
      if (board[row][col] == -1)
      {
        board[row][col] = 2;
      }
    }
  }

  for (int row = 0; row < height; row++)
  {
    for (int col = 0; col < width; col++)
    {
      if (board[row][col] == 2)
      {
        board[row][col] = 0;
      }
    }
  }
}

int main()
{

  int board[5][5] = {{1, 1, 1, 1, 1},
                           {1, 0, 1, 1, 1},
                           {1, 0, 0, 1, 1},
                           {1, 0, 0, 0, 1},
                           {1, 1, 1, 0, 1}};

  surreal_breakout(board, 5, 5);

  for (int row = 0; row < 5; row++)
  {
    for (int col = 0; col < 5; col++)
    {
      printf("%d ", board[row][col]);
    }
    printf("\n");
  }

  return 0;
}