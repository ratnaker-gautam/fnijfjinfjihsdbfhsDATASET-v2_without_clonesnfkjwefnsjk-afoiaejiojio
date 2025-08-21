//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: random
// **> Bingo Simulator <**
// By: @MrGohan

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void init_board(int board[][5]);
void print_board(int board[][5]);
int check_bingo(int board[][5]);
int get_random_number(int min, int max);

// Main function
int main()
{
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the bingo board
  int board[5][5];
  init_board(board);

  // Print the initial bingo board
  printf("Initial bingo board:\n");
  print_board(board);

  // Play the game until someone wins
  int bingo = 0;
  while (!bingo)
  {
    // Get a random number
    int number = get_random_number(1, 75);

    // Mark the number on the board
    for (int i = 0; i < 5; i++)
    {
      for (int j = 0; j < 5; j++)
      {
        if (board[i][j] == number)
        {
          board[i][j] = -1;
        }
      }
    }

    // Check if anyone has won
    bingo = check_bingo(board);
  }

  // Print the winning bingo board
  printf("Winning bingo board:\n");
  print_board(board);

  return 0;
}

// Initializes the bingo board with random numbers
void init_board(int board[][5])
{
  for (int i = 0; i < 5; i++)
  {
    for (int j = 0; j < 5; j++)
    {
      board[i][j] = get_random_number(1, 75);
    }
  }
}

// Prints the bingo board
void print_board(int board[][5])
{
  for (int i = 0; i < 5; i++)
  {
    for (int j = 0; j < 5; j++)
    {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Checks if anyone has won
int check_bingo(int board[][5])
{
  // Check rows
  for (int i = 0; i < 5; i++)
  {
    int count = 0;
    for (int j = 0; j < 5; j++)
    {
      if (board[i][j] == -1)
      {
        count++;
      }
    }
    if (count == 5)
    {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < 5; j++)
  {
    int count = 0;
    for (int i = 0; i < 5; i++)
    {
      if (board[i][j] == -1)
      {
        count++;
      }
    }
    if (count == 5)
    {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == -1 && board[1][1] == -1 && board[2][2] == -1 && board[3][3] == -1 && board[4][4] == -1)
  {
    return 1;
  }
  if (board[0][4] == -1 && board[1][3] == -1 && board[2][2] == -1 && board[3][1] == -1 && board[4][0] == -1)
  {
    return 1;
  }

  // No bingo yet
  return 0;
}

// Gets a random number between min and max
int get_random_number(int min, int max)
{
  return (rand() % (max - min + 1)) + min;
}