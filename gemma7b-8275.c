//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_GENERATIONS 10

int main()
{
  int generation = 0;
  int board[20][20] = {{0}};
  initBoard(board);

  while (generation < MAX_GENERATIONS)
  {
    calculateNextGeneration(board);
    drawBoard(board);
    generation++;
  }

  return 0;
}

void initBoard(int **board)
{
  for (int r = 0; r < 20; r++)
  {
    for (int c = 0; c < 20; c++)
    {
      board[r][c] = 0;
    }
  }
}

void calculateNextGeneration(int **board)
{
  int nextBoard[20][20] = {{0}};

  for (int r = 0; r < 20; r++)
  {
    for (int c = 0; c < 20; c++)
    {
      int neighbors = countNeighbors(board, r, c);

      if (board[r][c] == 1 && neighbors < 2)
      {
        nextBoard[r][c] = 0;
      }
      else if (board[r][c] == 0 && neighbors == 3)
      {
        nextBoard[r][c] = 1;
      }
      else
      {
        nextBoard[r][c] = board[r][c];
      }
    }
  }

  copyBoard(board, nextBoard);
}

void drawBoard(int **board)
{
  for (int r = 0; r < 20; r++)
  {
    for (int c = 0; c < 20; c++)
    {
      printf("%d ", board[r][c]);
    }
    printf("\n");
  }
}

int countNeighbors(int **board, int r, int c)
{
  int neighbors = 0;

  for (int dr = -1; dr <= 1; dr++)
  {
    for (int dc = -1; dc <= 1; dc++)
    {
      if (board[r + dr][c + dc] == 1)
      {
        neighbors++;
      }
    }
  }

  return neighbors;
}

void copyBoard(int **board, int **nextBoard)
{
  for (int r = 0; r < 20; r++)
  {
    for (int c = 0; c < 20; c++)
    {
      nextBoard[r][c] = board[r][c];
    }
  }
}