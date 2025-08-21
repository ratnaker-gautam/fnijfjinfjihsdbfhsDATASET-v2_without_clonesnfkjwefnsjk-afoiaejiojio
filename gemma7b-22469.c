//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

int main()
{
  int board[20][20];
  int x, y, n, i, j;

  // Initialize the game board
  for (x = 0; x < 20; x++)
  {
    for (y = 0; y < 20; y++)
    {
      board[x][y] = 0;
    }
  }

  // Get the number of generations
  printf("Enter the number of generations: ");
  scanf("%d", &n);

  // Simulate the game for the specified number of generations
  for (i = 0; i < n; i++)
  {
    // Calculate the number of neighbors for each cell
    for (x = 0; x < 20; x++)
    {
      for (y = 0; y < 20; y++)
      {
        int neighbors = 0;
        // Check the cells to the left
        if (board[x - 1][y] == 1)
        {
          neighbors++;
        }
        // Check the cells above
        if (board[x][y - 1] == 1)
        {
          neighbors++;
        }
        // Check the cells to the right
        if (board[x + 1][y] == 1)
        {
          neighbors++;
        }
        // Check the cells below
        if (board[x][y + 1] == 1)
        {
          neighbors++;
        }
        // Update the cell's status
        if (neighbors == 3)
        {
          board[x][y] = 1;
        }
        else if (neighbors == 2)
        {
          board[x][y] = 0;
        }
      }
    }
  }

  // Print the final game board
  for (x = 0; x < 20; x++)
  {
    for (y = 0; y < 20; y++)
    {
      printf("%d ", board[x][y]);
    }
    printf("\n");
  }

  return 0;
}