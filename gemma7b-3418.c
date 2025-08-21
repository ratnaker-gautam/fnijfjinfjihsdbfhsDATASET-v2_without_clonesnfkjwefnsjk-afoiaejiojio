//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'

int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                {0, 0, 0},
                                {0, 0, 0}};

int isBoardFull() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 0) {
        return 0;
      }
    }
  }

  return 1;
}

int checkWin() {
  // Horizontal win
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != 0) {
      return board[0][i];
    }
  }

  // Vertical win
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] != 0) {
      return board[j][0];
    }
  }

  // Diagonal win
  if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != 0) {
    return board[0][0];
  }

  // Draw
  if (isBoardFull()) {
    return -1;
  }

  return 0;
}

int main() {
  srand(time(NULL));

  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = 0;
    }
  }

  // Game loop
  int game_state = 0;
  char current_player = PLAYER_X;

  // Make the computer move
  int move_row = rand() % BOARD_SIZE;
  int move_col = rand() % BOARD_SIZE;

  // Place the move
  board[move_row][move_col] = current_player;

  // Check if the player won or there was a draw
  game_state = checkWin();

  // Print the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }

    printf("\n");
  }

  // Game over message
  switch (game_state) {
    case PLAYER_X:
      printf("Player X won!");
      break;
    case PLAYER_O:
      printf("Player O won!");
      break;
    case -1:
      printf("It's a draw!");
      break;
  }

  return 0;
}