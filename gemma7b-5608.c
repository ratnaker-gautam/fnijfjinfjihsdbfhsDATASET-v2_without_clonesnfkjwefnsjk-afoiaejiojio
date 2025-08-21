//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT -1
#define PLAYER_X 0
#define PLAYER_O 1

int main()
{
  int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

  int player = PLAYER_X;
  int move_count = 0;

  // Seed the random number generator
  srand(time(NULL));

  // Play until someone wins or it's a draw
  while (!board[0][0] && !board[0][1] && !board[0][2] &&
         !board[1][0] && !board[1][1] && !board[1][2] &&
         !board[2][0] && !board[2][1] && !board[2][2])
  {
    // Get the next move
    int move = rand() % 9;

    // If the move is valid, make it
    if (board[move / BOARD_SIZE][move % BOARD_SIZE] == EMPTY_SPOT)
    {
      board[move / BOARD_SIZE][move % BOARD_SIZE] = player;
      move_count++;
    }

    // Switch to the next player
    player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
  }

  // Print the board
  for (int i = 0; i < BOARD_SIZE; i++)
  {
    for (int j = 0; j < BOARD_SIZE; j++)
    {
      printf("%d ", board[i][j]);
    }

    printf("\n");
  }

  // Print the winner or draw message
  if (board[0][0] == player)
  {
    printf("Player %d won!", player);
  }
  else if (move_count == 9)
  {
    printf("It's a draw!");
  }
  else
  {
    printf("Error!");
  }

  return 0;
}