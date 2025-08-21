//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>

void draw_board(int **board, int size)
{
  for(int r = 0; r < size; r++)
  {
    for(int c = 0; c < size; c++)
    {
      printf("%c ", board[r][c]);
    }
    printf("\n");
  }
}

int main()
{
  int size = 5;
  int **board = NULL;

  board = (int **)malloc(size * sizeof(int *));
  for(int r = 0; r < size; r++)
  {
    board[r] = (int *)malloc(size * sizeof(int));
  }

  // Initialize the board
  for(int r = 0; r < size; r++)
  {
    for(int c = 0; c < size; c++)
    {
      board[r][c] = 0;
    }
  }

  board[1][1] = 1;
  board[2][2] = 1;
  board[2][3] = 1;
  board[3][2] = 1;

  draw_board(board, size);

  // Game loop
  while(1)
  {
    // Calculate the next generation
    int **next_board = (int **)malloc(size * sizeof(int *));
    for(int r = 0; r < size; r++)
    {
      next_board[r] = (int *)malloc(size * sizeof(int));
    }

    for(int r = 0; r < size; r++)
    {
      for(int c = 0; c < size; c++)
      {
        int neighbors = 0;
        if(r > 0) neighbors++;
        if(r < size - 1) neighbors++;
        if(c > 0) neighbors++;
        if(c < size - 1) neighbors++;

        next_board[r][c] = board[r][c] + neighbors - 2;
      }
    }

    // Draw the next generation
    draw_board(next_board, size);

    // Free the memory
    for(int r = 0; r < size; r++)
    {
      free(next_board[r]);
    }
    free(next_board);

    // Check if the game is over
    if(board[0][0] == size - 1 && board[0][size - 1] == size - 1)
    {
      break;
    }

    // Copy the next generation to the board
    for(int r = 0; r < size; r++)
    {
      for(int c = 0; c < size; c++)
      {
        board[r][c] = next_board[r][c];
      }
    }
  }

  // Free the memory
  for(int r = 0; r < size; r++)
  {
    free(board[r]);
  }
  free(board);

  return 0;
}