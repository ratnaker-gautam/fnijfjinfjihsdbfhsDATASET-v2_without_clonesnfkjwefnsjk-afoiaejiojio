//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>

#define CELL_SIZE 10
#define BOARD_SIZE 100

// Function to draw the game board
void draw_board(char board[BOARD_SIZE][CELL_SIZE]) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < CELL_SIZE; j++) {
      if (board[i][j] == '1') {
        printf("X");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

// Function to update the game board
void update_board(char board[BOARD_SIZE][CELL_SIZE], int generations) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < CELL_SIZE; j++) {
      // Check if the cell is alive and has two or three alive neighbors
      if (board[i][j] == '1' &&
          (board[i][j-1] == '1' || board[i][j+1] == '1' || board[i-1][j] == '1' || board[i+1][j] == '1') &&
          // If the cell is alive and has two or three alive neighbors, leave it alive
          (board[i][j] == '1')) {
        board[i][j] = '1';
      } else if (board[i][j] == '1' &&
                 // If the cell is alive and has less than two alive neighbors, die
                 !(board[i][j-1] == '1' || board[i][j+1] == '1' || board[i-1][j] == '1' || board[i+1][j] == '1')) {
        board[i][j] = '0';
      }
    }
  }
  generations++;
}

int main() {
  char board[BOARD_SIZE][CELL_SIZE];
  int generations = 0;

  // Initialize the game board with random values
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < CELL_SIZE; j++) {
      board[i][j] = '0' + (rand() % 2);
    }
  }

  // Draw the game board
  draw_board(board);

  // Update the game board for generations
  while (generations < 100) {
    update_board(board, generations);
    generations++;
  }

  // Draw the final game board
  draw_board(board);

  return 0;
}