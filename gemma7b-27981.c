//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: inquisitive
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'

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

int has_player_won(char player) {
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

void place_piece(char player, int row, int col) {
  if (board[row][col] != 0) {
    return;
  }
  board[row][col] = player;
}

int main() {
  srand(time(NULL));

  // Game loop
  while (!is_board_full() && !has_player_won(PLAYER_X) && !has_player_won(PLAYER_O)) {
    // Get the player's move
    int row = rand() % BOARD_SIZE;
    int col = rand() % BOARD_SIZE;

    // Place the piece
    place_piece(PLAYER_X, row, col);
  }

  // Check if the game has ended
  if (has_player_won(PLAYER_X)) {
    printf("Player X has won!");
  } else if (has_player_won(PLAYER_O)) {
    printf("Player O has won!");
  } else {
    printf("It's a draw!");
  }

  return 0;
}