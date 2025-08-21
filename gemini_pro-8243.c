//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9
#define N_BOXES 9
#define N_ROWS 3
#define N_COLS 3

int main(void) {
  // Initialize the game board
  int board[N][N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      board[i][j] = 0;
    }
  }

  // Initialize the boxes
  int boxes[N_BOXES];
  for (int i = 0; i < N_BOXES; i++) {
    boxes[i] = 0;
  }

  // Initialize the player's turn
  int player = 1;

  // Game loop
  while (1) {
    // Print the game board
    printf("\n");
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
        if (board[i][j] == 0) {
          printf(" ");
        } else if (board[i][j] == 1) {
          printf("X");
        } else if (board[i][j] == 2) {
          printf("O");
        }
      }
      printf("\n");
    }

    // Get the player's move
    int row, col;
    printf("Player %d's turn: ", player);
    scanf("%d %d", &row, &col);

    // Check if the move is valid
    if (row < 0 || row >= N || col < 0 || col >= N || board[row][col] != 0) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Make the move
    board[row][col] = player;

    // Check if the player has won
    int winner = check_win(board);
    if (winner != 0) {
      printf("Player %d wins!\n", winner);
      break;
    }

    // Check if the game is a draw
    int draw = check_draw(board);
    if (draw) {
      printf("Draw!\n");
      break;
    }

    // Switch the player's turn
    player = 3 - player;
  }

  return 0;
}

// Check if a player has won
int check_win(int board[N][N]) {
  // Check rows
  for (int i = 0; i < N; i++) {
    if (board[i][0] != 0 && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0];
    }
  }

  // Check columns
  for (int j = 0; j < N; j++) {
    if (board[0][j] != 0 && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return board[0][j];
    }
  }

  // Check diagonals
  if (board[0][0] != 0 && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0];
  }
  if (board[0][2] != 0 && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2];
  }

  // No winner yet
  return 0;
}

// Check if the game is a draw
int check_draw(int board[N][N]) {
  // Check if there are any empty squares
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (board[i][j] == 0) {
        return 0;
      }
    }
  }

  // Game is a draw
  return 1;
}