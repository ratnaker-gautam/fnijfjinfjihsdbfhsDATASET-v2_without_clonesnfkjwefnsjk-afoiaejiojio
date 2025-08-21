//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: lively
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h> // for usleep()

#define WIDTH 80
#define HEIGHT 25
#define GENERATION_DELAY 100000 // in microseconds

// The game board
char board[HEIGHT][WIDTH];

// The next-generation board
char next_board[HEIGHT][WIDTH];

// Initialize the game board
void init_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = rand() % 2; // 0 or 1
    }
  }
}

// Print the game board
void print_board() {
  system("clear"); // clear the screen
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j] ? '#' : ' ');
    }
    printf("\n");
  }
  fflush(stdout); // flush the output buffer
}

// Update the game board to the next generation
void update_board() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      // Count the number of live neighbors
      int neighbors = 0;
      for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
          if (x == 0 && y == 0) {
            continue; // don't count the cell itself
          }
          int nx = (i + x + HEIGHT) % HEIGHT; // wrap around
          int ny = (j + y + WIDTH) % WIDTH; // wrap around
          neighbors += board[nx][ny];
        }
      }

      // Apply the rules of the Game of Life
      if (board[i][j]) {
        // A live cell with fewer than two live neighbors dies.
        // A live cell with two or three live neighbors lives.
        // A live cell with more than three live neighbors dies.
        next_board[i][j] = (neighbors == 2 || neighbors == 3);
      } else {
        // A dead cell with exactly three live neighbors is born.
        next_board[i][j] = (neighbors == 3);
      }
    }
  }

  // Copy the next-generation board to the current board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = next_board[i][j];
    }
  }
}

// Main game loop
int main() {
  init_board();
  while (1) {
    print_board();
    update_board();
    usleep(GENERATION_DELAY); // delay between generations
  }
  return 0;
}