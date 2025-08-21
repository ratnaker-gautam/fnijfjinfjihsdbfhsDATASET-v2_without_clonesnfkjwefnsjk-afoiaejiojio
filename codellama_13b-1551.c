//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: enthusiastic
// A unique C Game of Life example program in an enthusiastic style
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define CELL_SIZE 10

// Function to print the game board
void print_board(int board[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (board[i][j] == 1) {
        printf("X ");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }
}

// Function to check if a cell is alive
int is_alive(int board[ROWS][COLS], int row, int col) {
  int neighbors = 0;
  for (int i = row - 1; i <= row + 1; i++) {
    for (int j = col - 1; j <= col + 1; j++) {
      if (i == row && j == col) {
        continue;
      }
      if (i >= 0 && i < ROWS && j >= 0 && j < COLS) {
        neighbors += board[i][j];
      }
    }
  }
  return neighbors == 3 || (neighbors == 2 && board[row][col] == 1);
}

// Function to update the game board
void update_board(int board[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (is_alive(board, i, j)) {
        board[i][j] = 1;
      } else {
        board[i][j] = 0;
      }
    }
  }
}

// Function to run the game
void run_game(int board[ROWS][COLS]) {
  while (1) {
    print_board(board);
    update_board(board);
    sleep(1);
  }
}

// Main function
int main() {
  int board[ROWS][COLS] = {0};
  board[4][4] = 1;
  board[4][5] = 1;
  board[4][6] = 1;
  run_game(board);
  return 0;
}