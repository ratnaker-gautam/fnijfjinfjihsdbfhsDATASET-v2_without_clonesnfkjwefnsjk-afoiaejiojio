//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

int main() {
  // Create a game board
  int board[WIDTH][HEIGHT] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
  };

  // Seed the random number generator
  srand(time(NULL));

  // Randomly set some cells to alive
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      if (rand() % 20 == 0) {
        board[x][y] = 1;
      }
    }
  }

  // Simulate life for 10 generations
  for (int gen = 0; gen < 10; gen++) {
    // Calculate the number of neighbors for each cell
    for (int x = 0; x < WIDTH; x++) {
      for (int y = 0; y < HEIGHT; y++) {
        int neighbors = 0;
        for (int dx = -1; dx <= 1; dx++) {
          for (int dy = -1; dy <= 1; dy++) {
            if (x + dx >= 0 && x + dx < WIDTH && y + dy >= 0 && y + dy < HEIGHT && board[x + dx][y + dy] == 1) {
              neighbors++;
            }
          }
        }
        // Update the cell's state based on the number of neighbors
        if (board[x][y] == 1 && neighbors < 2) {
          board[x][y] = 0;
        } else if (board[x][y] == 0 && neighbors == 3) {
          board[x][y] = 1;
        }
      }
    }
  }

  // Print the final game board
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      printf("%d ", board[x][y]);
    }
    printf("\n");
  }

  return 0;
}