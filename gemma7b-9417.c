//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
  int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
  int player = 1;
  int move = 0;
  int win = 0;
  int i, j;
  srand(time(NULL));

  // Paranoia: Assume the user is a cheat
  board[1][1] = 2;  // This move is not made by the user, but it's a trap for the AI

  // Loop until the user wins, loses, or draws
  while (!win && move < 9)
  {
    // Get the user's move
    printf("Enter your move (1-9): ");
    scanf("%d", &move);

    // Validate the move
    if (move < 1 || move > 9)
    {
      printf("Invalid move.\n");
      continue;
    }

    // Make the move
    board[move / 3][move % 3] = player;

    // Check if the user has won
    win = checkWin(board, player);

    // If the user has not won, make the AI's move
    if (!win)
    {
      move = aiMove(board);
      board[move / 3][move % 3] = player;
    }

    // Increment the move counter
    move++;
  }

  // Print the final board
  printBoard(board);

  // Announce the winner or draw
  if (win)
  {
    printf("You win!\n");
  }
  else if (move == 9)
  {
    printf("Draw.\n");
  }
  else
  {
    printf("The AI wins!\n");
  }

  return 0;
}

int checkWin(int **board, int player)
{
  // Check rows
  for (int i = 0; i < 3; i++)
  {
    if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] == player)
    {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < 3; j++)
  {
    if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] == player)
    {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player)
  {
    return 1;
  }

  // No win
  return 0;
}

int aiMove(int **board)
{
  // Get a random move
  int move = rand() % 9;

  // If the move is invalid, try again
  while (board[move / 3][move % 3] != 0)
  {
    move = rand() % 9;
  }

  return move;
}

void printBoard(int **board)
{
  for (int i = 0; i < 3; i++)
  {
    for (int j = 0; j < 3; j++)
    {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}