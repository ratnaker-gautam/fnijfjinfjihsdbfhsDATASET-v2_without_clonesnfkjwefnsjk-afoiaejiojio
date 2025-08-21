//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// The board size
#define WIDTH 80
#define HEIGHT 24

// Cell states
#define DEAD 0
#define ALIVE 1

// A single cell on the board
typedef struct {
  int state;
  int neighbors;
} Cell;

// The game board
Cell board[HEIGHT][WIDTH];

// Initialize the board with random cell states
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j].state = rand() % 2;
    }
  }
}

// Count the number of living neighbors for a cell
int count_neighbors(int x, int y) {
  int count = 0;

  // Loop through all 8 neighboring cells
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      // Skip the cell itself
      if (i == 0 && j == 0) {
        continue;
      }
      // Wrap around the edges of the board
      int nx = (x + i + WIDTH) % WIDTH;
      int ny = (y + j + HEIGHT) % HEIGHT;

      // Count the living neighbor
      if (board[ny][nx].state == ALIVE) {
        count++;
      }
    }
  }

  return count;
}

// Update the state of a cell based on the number of living neighbors
void update_cell(int x, int y) {
  int neighbors = count_neighbors(x, y);

  // Apply the rules of the Game of Life
  if (board[y][x].state == ALIVE) {
    if (neighbors < 2 || neighbors > 3) {
      board[y][x].state = DEAD;
    }
  } else {
    if (neighbors == 3) {
      board[y][x].state = ALIVE;
    }
  }
}

// Play one generation of the Game of Life
void play_generation() {
  // Create a temporary board to store the new cell states
  Cell new_board[HEIGHT][WIDTH];

  // Loop through all cells on the board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      // Update the state of the cell
      update_cell(j, i);

      // Copy the new state to the temporary board
      new_board[i][j] = board[i][j];
    }
  }

  // Copy the temporary board back to the original board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = new_board[i][j];
    }
  }
}

// Print the board to the console
void print_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (board[i][j].state == ALIVE) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  // Initialize the board
  init_board();

  // Play the Game of Life for 100 generations
  for (int i = 0; i < 100; i++) {
    // Update the board
    play_generation();

    // Print the board
    print_board();
    printf("\n");
  }

  return 0;
}