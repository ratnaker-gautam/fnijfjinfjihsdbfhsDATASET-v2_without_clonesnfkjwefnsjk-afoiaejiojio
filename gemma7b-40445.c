//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

int main()
{
  system("clear");
  printf("Congratulations, you've won the game of Life!\n");
  printf("But... you're playing a special version called Surprised Life.\n");
  printf("Prepare for a twist...\n");

  // Create a 2D array to store the game board
  int board[10][10] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

  // Initialize the game board with some random cells
  for (int i = 0; i < 10; i++)
  {
    for (int j = 0; j < 10; j++)
    {
      board[i][j] = rand() % 2;
    }
  }

  // Play the game
  int generation = 0;
  while (!board[5][5] && generation < 10)
  {
    // Calculate the next generation of cells
    for (int i = 0; i < 10; i++)
    {
      for (int j = 0; j < 10; j++)
      {
        int numNeighbors = 0;
        for (int x = -1; x <= 1; x++)
        {
          for (int y = -1; y <= 1; y++)
          {
            if (board[i + x][j + y] == 1)
            {
              numNeighbors++;
            }
          }
        }

        if (board[i][j] == 1 && numNeighbors < 2)
        {
          board[i][j] = 0;
        }
        else if (board[i][j] == 0 && numNeighbors == 3)
        {
          board[i][j] = 1;
        }
      }
    }

    // Draw the game board
    for (int i = 0; i < 10; i++)
    {
      for (int j = 0; j < 10; j++)
      {
        printf("%d ", board[i][j]);
      }
      printf("\n");
    }

    // Increment the generation
    generation++;
  }

  // Print the final game board
  printf("The final game board:\n");
  for (int i = 0; i < 10; i++)
  {
    for (int j = 0; j < 10; j++)
    {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}