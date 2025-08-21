//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT '-'
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Global variables
char board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

char current_player = PLAYER_X;

// Function to place a piece on the board
void place_piece(int row, int col) {
  if (board[row][col] != EMPTY_SPOT) {
    return;
  }

  board[row][col] = current_player;
}

// Function to check if the player has won
int has_player_won() {
  // Check rows
  for (int r = 0; r < BOARD_SIZE; r++) {
    if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] != EMPTY_SPOT) {
      return 1;
    }
  }

  // Check columns
  for (int c = 0; c < BOARD_SIZE; c++) {
    if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] != EMPTY_SPOT) {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != EMPTY_SPOT) {
    return 1;
  }

  // If all else fails, it's a draw
  return 0;
}

int main() {
  // Game loop
  while (!has_player_won() && board[2][2] != EMPTY_SPOT) {
    // Get the player's move
    int row, col;
    printf("Enter row and column (1-3): ");
    scanf("%d %d", &row, &col);

    // Place the piece
    place_piece(row, col);

    // Switch to the next player
    current_player = (current_player == PLAYER_X) ? PLAYER_O : PLAYER_X;
  }

  // Check if the player has won or it's a draw
  if (has_player_won()) {
    printf("Congratulations! %c has won!", current_player);
  } else {
    printf("It's a draw!");
  }

  return 0;
}