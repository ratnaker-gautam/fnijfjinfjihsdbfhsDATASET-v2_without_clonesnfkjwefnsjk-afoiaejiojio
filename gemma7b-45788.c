//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int main()
{
  int board[MAX][MAX];
  int i, j, k, l, generation = 0;

  // Initialize the board
  for (i = 0; i < MAX; i++)
  {
    for (j = 0; j < MAX; j++)
    {
      board[i][j] = 0;
    }
  }

  // Seed the board with random life
  for (k = 0; k < MAX; k++)
  {
    for (l = 0; l < MAX; l++)
    {
      board[k][l] = rand() % 2;
    }
  }

  // Game loop
  while (1)
  {
    generation++;

    // Calculate the next generation
    for (i = 0; i < MAX; i++)
    {
      for (j = 0; j < MAX; j++)
      {
        int neighbors = 0;

        // Count the number of neighbors
        for (k = -1; k <= 1; k++)
        {
          for (l = -1; l <= 1; l++)
          {
            if (board[i + k][j + l] == 1)
            {
              neighbors++;
            }
          }
        }

        // Apply the rules of life
        if (board[i][j] == 1 && neighbors < 2)
        {
          board[i][j] = 0;
        }
        else if (board[i][j] == 0 && neighbors == 3)
        {
          board[i][j] = 1;
        }
      }
    }

    // Print the board
    for (i = 0; i < MAX; i++)
    {
      for (j = 0; j < MAX; j++)
      {
        printf("%d ", board[i][j]);
      }
      printf("\n");
    }

    // Check if the game is over
    if (generation > 10)
    {
      break;
    }
  }

  return 0;
}