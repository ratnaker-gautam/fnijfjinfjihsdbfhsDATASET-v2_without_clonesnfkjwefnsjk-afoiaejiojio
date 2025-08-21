//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
  // Seed the random number generator
  srand(time(NULL));

  // Create a 3x3 Tic Tac Toe board
  char board[3][3] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};

  // Initialize the player's move
  int move = -1;

  // Loop until the game is over
  while (move != 9)
  {
    // Get the player's move
    move = rand() % 9;

    // If the move is valid, make the move
    if (board[move / 3][move % 3] == ' ')
    {
      board[move / 3][move % 3] = 'X';
    }
  }

  // Print the board
  for (int i = 0; i < 3; i++)
  {
    for (int j = 0; j < 3; j++)
    {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }

  // Check if the player won
  if (board[0][0] == 'X' || board[0][1] == 'X' || board[0][2] == 'X' ||
    board[1][0] == 'X' || board[1][1] == 'X' || board[1][2] == 'X' ||
    board[2][0] == 'X' || board[2][1] == 'X' || board[2][2] == 'X')
  {
    printf("You won!");
  }
  else
  {
    printf("It's a draw!");
  }

  return 0;
}