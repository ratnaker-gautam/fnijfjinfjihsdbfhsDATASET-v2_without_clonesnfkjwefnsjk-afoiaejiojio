//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: minimalist
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2

int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
{0, 0, 0},
{0, 0, 0}};

int is_board_full() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 0) {
        return 0;
      }
    }
  }
  return 1;
}

int has_player_won(int player) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
    return 1;
  }
  if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
    return 1;
  }

  return 0;
}

int main() {
  int player = PLAYER_X;
  int game_status = 0;

  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Play the game
  while (!game_status) {
    // Get the player's move
    int move_x = rand() % BOARD_SIZE;
    int move_y = rand() % BOARD_SIZE;

    // Check if the move is valid
    if (board[move_x][move_y] != 0) {
      continue;
    }

    // Make the move
    board[move_x][move_y] = player;

    // Check if the player has won
    game_status = has_player_won(player);

    // If the board is full, it's a draw
    if (is_board_full()) {
      game_status = 2;
    }

    // Switch to the next player
    player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
  }

  // Print the winner or draw
  switch (game_status) {
    case 1:
      printf("Player %d has won!", player);
      break;
    case 2:
      printf("It's a draw!");
      break;
  }

  return 0;
}