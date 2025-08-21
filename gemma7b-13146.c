//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_CHAR ' '
#define PLAYER_CHAR 'X'
#define COMPUTER_CHAR 'O'

int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR},
                              {EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR},
                              {EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR}};

int is_board_full() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY_CHAR) {
        return 0;
      }
    }
  }
  return 1;
}

int is_player_win(char player) {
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

void place_move(char player, int row, int col) {
  if (board[row][col] != EMPTY_CHAR) {
    return;
  }

  board[row][col] = player;
}

int main() {
  char current_player = PLAYER_CHAR;
  int game_over = 0;

  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY_CHAR;
    }
  }

  // Play the game
  while (!game_over) {
    // Get the player's move
    int row = rand() % BOARD_SIZE;
    int col = rand() % BOARD_SIZE;

    // Place the move
    place_move(current_player, row, col);

    // Check if the player has won
    if (is_player_win(current_player)) {
      game_over = 1;
    }

    // If the board is full, it's a draw
    else if (is_board_full()) {
      game_over = 1;
    }

    // Switch to the next player
    current_player = (current_player == PLAYER_CHAR) ? COMPUTER_CHAR : PLAYER_CHAR;
  }

  // Game over!
  printf("Game Over!");

  return 0;
}