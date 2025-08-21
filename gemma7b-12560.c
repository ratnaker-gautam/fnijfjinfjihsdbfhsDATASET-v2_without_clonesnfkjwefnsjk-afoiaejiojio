//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define N 9

#define EMPTY 0
#define FULL 1

int sudoku[N][N] = {{EMPTY, EMPTY, EMPTY, FULL, FULL, EMPTY, EMPTY, EMPTY, FULL},
                          {EMPTY, FULL, EMPTY, EMPTY, EMPTY, FULL, EMPTY, EMPTY, EMPTY},
                          {FULL, EMPTY, EMPTY, FULL, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                          {EMPTY, EMPTY, FULL, EMPTY, FULL, EMPTY, EMPTY, EMPTY, EMPTY},
                          {EMPTY, FULL, EMPTY, EMPTY, EMPTY, FULL, EMPTY, EMPTY, EMPTY},
                          {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, FULL, EMPTY, FULL},
                          {EMPTY, EMPTY, EMPTY, FULL, EMPTY, EMPTY, EMPTY, FULL, EMPTY},
                          {EMPTY, FULL, EMPTY, EMPTY, EMPTY, FULL, EMPTY, EMPTY, FULL},
                          {FULL, EMPTY, EMPTY, FULL, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY}};

void solveSudoku()
{
  for (int i = 0; i < N; i++)
  {
    for (int j = 0; j < N; j++)
    {
      if (sudoku[i][j] == EMPTY)
      {
        for (int k = 0; k < N; k++)
        {
          if (sudoku[i][k] != FULL && sudoku[k][j] != FULL && sudoku[i][j] != FULL)
          {
            sudoku[i][j] = k + 1;
            solveSudoku();
            sudoku[i][j] = EMPTY;
          }
        }
      }
    }
  }
  return;
}

int main()
{
  solveSudoku();

  for (int i = 0; i < N; i++)
  {
    for (int j = 0; j < N; j++)
    {
      printf("%d ", sudoku[i][j]);
    }
    printf("\n");
  }

  return 0;
}