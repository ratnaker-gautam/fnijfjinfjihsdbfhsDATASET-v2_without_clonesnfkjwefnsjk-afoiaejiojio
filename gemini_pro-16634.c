//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define WIDTH 80
#define HEIGHT 25

// Define the number of generations to run
#define GENERATIONS 100

// Define the initial population density
#define DENSITY 0.5

// Define the neighborhood size
#define NEIGHBORHOOD 8

// Define the cell states
#define DEAD 0
#define ALIVE 1

// Create the game board
int board[WIDTH][HEIGHT];

// Initialize the game board
void init_board()
{
  // Set all cells to dead
  for (int i = 0; i < WIDTH; i++)
  {
    for (int j = 0; j < HEIGHT; j++)
    {
      board[i][j] = DEAD;
    }
  }

  // Randomly set some cells to alive
  for (int i = 0; i < WIDTH; i++)
  {
    for (int j = 0; j < HEIGHT; j++)
    {
      if ((double)rand() / RAND_MAX < DENSITY)
      {
        board[i][j] = ALIVE;
      }
    }
  }
}

// Print the game board
void print_board()
{
  for (int i = 0; i < WIDTH; i++)
  {
    for (int j = 0; j < HEIGHT; j++)
    {
      printf("%c", board[i][j] == ALIVE ? '#' : '.');
    }
    printf("\n");
  }
}

// Update the game board
void update_board()
{
  // Create a temporary board to store the new cell states
  int new_board[WIDTH][HEIGHT];

  // Loop through each cell in the game board
  for (int i = 0; i < WIDTH; i++)
  {
    for (int j = 0; j < HEIGHT; j++)
    {
      // Count the number of alive neighbors
      int neighbors = 0;
      for (int k = -1; k <= 1; k++)
      {
        for (int l = -1; l <= 1; l++)
        {
          if (k == 0 && l == 0)
          {
            continue;
          }
          int x = (i + k + WIDTH) % WIDTH;
          int y = (j + l + HEIGHT) % HEIGHT;
          neighbors += board[x][y];
        }
      }

      // Apply the rules of the Game of Life
      if (board[i][j] == ALIVE)
      {
        if (neighbors < 2 || neighbors > 3)
        {
          new_board[i][j] = DEAD;
        }
        else
        {
          new_board[i][j] = ALIVE;
        }
      }
      else
      {
        if (neighbors == 3)
        {
          new_board[i][j] = ALIVE;
        }
        else
        {
          new_board[i][j] = DEAD;
        }
      }
    }
  }

  // Copy the new cell states to the game board
  for (int i = 0; i < WIDTH; i++)
  {
    for (int j = 0; j < HEIGHT; j++)
    {
      board[i][j] = new_board[i][j];
    }
  }
}

// Main function
int main()
{
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Print the initial game board
  print_board();

  // Update the game board for the specified number of generations
  for (int generation = 0; generation < GENERATIONS; generation++)
  {
    // Update the game board
    update_board();

    // Print the game board
    print_board();

    // Wait for the user to press a key
    getchar();
  }

  return 0;
}