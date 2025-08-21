//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Game of Life board dimensions
#define ROWS 20
#define COLS 80

// Game of Life cell states
#define DEAD 0
#define ALIVE 1

// Game of Life board
int board[ROWS][COLS];

// Game of Life neighbor offsets
int neighbor_offsets[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

// Initialize the Game of Life board
void initialize_board() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = DEAD;
    }
  }
}

// Randomly generate a Game of Life board
void generate_random_board() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

// Count the number of living neighbors of a cell
int count_neighbors(int row, int col) {
  int count = 0;
  for (int i = 0; i < 8; i++) {
    int neighbor_row = row + neighbor_offsets[i][0];
    int neighbor_col = col + neighbor_offsets[i][1];
    if (neighbor_row >= 0 && neighbor_row < ROWS && neighbor_col >= 0 && neighbor_col < COLS && board[neighbor_row][neighbor_col] == ALIVE) {
      count++;
    }
  }
  return count;
}

// Update the Game of Life board
void update_board() {
  int new_board[ROWS][COLS];
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      int neighbors = count_neighbors(i, j);
      if (board[i][j] == ALIVE) {
        if (neighbors < 2 || neighbors > 3) {
          new_board[i][j] = DEAD;
        } else {
          new_board[i][j] = ALIVE;
        }
      } else {
        if (neighbors == 3) {
          new_board[i][j] = ALIVE;
        } else {
          new_board[i][j] = DEAD;
        }
      }
    }
  }
  memcpy(board, new_board, sizeof(board));
}

// Print the Game of Life board
void print_board() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c", board[i][j] == ALIVE ? '#' : '.');
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the Game of Life board
  initialize_board();

  // Generate a random Game of Life board
  // generate_random_board();

  // Print the Game of Life board
  print_board();

  // Update the Game of Life board 100 times
  for (int i = 0; i < 100; i++) {
    update_board();

    // Print the Game of Life board
    print_board();
  }

  return 0;
}