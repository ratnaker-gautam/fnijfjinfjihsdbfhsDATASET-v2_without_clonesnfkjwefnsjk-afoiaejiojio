//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT -1
#define PLAYER_X 1
#define PLAYER_O 2

int main()
{
  // Seed the random number generator
  srand(time(NULL));

  // Create the game board
  int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

  // Set up the player's move
  int player_move[2] = {EMPTY_SPOT, EMPTY_SPOT};

  // Determine the player who starts
  int player_start = rand() % 2;

  // Game loop
  while (!winner(board, player_move, player_start) && !board_full(board))
  {
    // Get the player's move
    get_move(board, player_move);

    // Place the player's mark on the board
    board[player_move[0]][player_move[1]] = player_start;

    // Switch turns
    player_start = (player_start == PLAYER_X) ? PLAYER_O : PLAYER_X;
  }

  // Check if the player won or if the board is full
  if (winner(board, player_move, player_start))
  {
    printf("Player %d won!", player_start);
  }
  else
  {
    printf("It's a draw!");
  }

  return 0;
}

// Function to check if the player won
int winner(int **board, int *player_move, int player_start)
{
  // Check rows
  for (int r = 0; r < BOARD_SIZE; r++)
  {
    if (board[r][0] == player_start && board[r][1] == player_start && board[r][2] == player_start)
    {
      return 1;
    }
  }

  // Check columns
  for (int c = 0; c < BOARD_SIZE; c++)
  {
    if (board[0][c] == player_start && board[1][c] == player_start && board[2][c] == player_start)
    {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == player_start && board[1][1] == player_start && board[2][2] == player_start)
  {
    return 1;
  }

  // If all else fails, it's a draw
  return 0;
}

// Function to check if the board is full
int board_full(int **board)
{
  for (int r = 0; r < BOARD_SIZE; r++)
  {
    for (int c = 0; c < BOARD_SIZE; c++)
    {
      if (board[r][c] == EMPTY_SPOT)
      {
        return 0;
      }
    }
  }

  // If all spots are filled, it's a draw
  return 1;
}

// Function to get the player's move
void get_move(int **board, int *player_move)
{
  // Prompt the player for their move
  printf("Enter your move (e.g. 0-2, 0-2): ");

  // Get the player's move
  scanf("%d %d", &player_move[0], &player_move[1]);

  // Validate the move
  while (!valid_move(board, player_move))
  {
    printf("Invalid move. Please try again: ");
    scanf("%d %d", &player_move[0], &player_move[1]);
  }
}

// Function to validate the move
int valid_move(int **board, int *player_move)
{
  // Check if the move is within the board bounds
  if (player_move[0] < 0 || player_move[0] >= BOARD_SIZE || player_move[1] < 0 || player_move[1] >= BOARD_SIZE)
  {
    return 0;
  }

  // Check if the spot is empty
  if (board[player_move[0]][player_move[1]] != EMPTY_SPOT)
  {
    return 0;
  }

  // If all conditions are met, the move is valid
  return 1;
}