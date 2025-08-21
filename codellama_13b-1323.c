//Code Llama-13B DATASET v1.0 Category: Game ; Style: satisfied
// C Game Example Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

// Function to initialize the game board
void init_board(int board[MAX_ROWS][MAX_COLS]) {
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      board[i][j] = 0;
    }
  }
}

// Function to print the game board
void print_board(int board[MAX_ROWS][MAX_COLS]) {
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLS; j++) {
      if (board[i][j] == 1) {
        printf("X ");
      } else {
        printf("- ");
      }
    }
    printf("\n");
  }
}

// Function to check if a player has won
int check_win(int board[MAX_ROWS][MAX_COLS]) {
  // Check rows
  for (int i = 0; i < MAX_ROWS; i++) {
    int count = 0;
    for (int j = 0; j < MAX_COLS; j++) {
      if (board[i][j] == 1) {
        count++;
      }
    }
    if (count == MAX_COLS) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < MAX_COLS; j++) {
    int count = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
      if (board[i][j] == 1) {
        count++;
      }
    }
    if (count == MAX_ROWS) {
      return 1;
    }
  }

  // Check diagonals
  for (int i = 0; i < MAX_ROWS; i++) {
    int count = 0;
    for (int j = 0; j < MAX_COLS; j++) {
      if (board[i][j] == 1) {
        count++;
      }
    }
    if (count == MAX_COLS) {
      return 1;
    }
  }

  for (int j = 0; j < MAX_COLS; j++) {
    int count = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
      if (board[i][j] == 1) {
        count++;
      }
    }
    if (count == MAX_ROWS) {
      return 1;
    }
  }

  return 0;
}

// Function to make a move
void make_move(int board[MAX_ROWS][MAX_COLS], int row, int col, int player) {
  board[row][col] = player;
}

// Main function
int main() {
  int board[MAX_ROWS][MAX_COLS];
  int player = 1;

  // Initialize the board
  init_board(board);

  // Print the board
  print_board(board);

  // Make moves
  while (1) {
    int row, col;
    printf("Player %d, enter row and column: ", player);
    scanf("%d %d", &row, &col);
    make_move(board, row, col, player);
    print_board(board);
    if (check_win(board)) {
      printf("Player %d wins!", player);
      break;
    }
    player = player == 1 ? 2 : 1;
  }

  return 0;
}