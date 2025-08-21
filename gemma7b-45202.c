//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: futuristic
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the game board
  int board[WIDTH][HEIGHT] = {{0}};

  // Initialize the board with random cells
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      board[x][y] = rand() % 2;
    }
  }

  // Play the game for a number of rounds
  for (int round = 0; round < 10; round++) {

    // Calculate the next generation of cells
    int next_board[WIDTH][HEIGHT] = {{0}};

    // Iterate over the cells
    for (int x = 0; x < WIDTH; x++) {
      for (int y = 0; y < HEIGHT; y++) {

        // Calculate the number of neighbors
        int num_neighbors = 0;
        for (int dx = -1; dx <= 1; dx++) {
          for (int dy = -1; dy <= 1; dy++) {
            if (x + dx >= 0 && x + dx < WIDTH && y + dy >= 0 && y + dy < HEIGHT) {
              if (board[x + dx][y + dy] == 1) {
                num_neighbors++;
              }
            }
          }
        }

        // Apply the rules of survival and reproduction
        if (board[x][y] == 1) {
          if (num_neighbors < 2) {
            next_board[x][y] = 0;
          } else if (num_neighbors == 2) {
            next_board[x][y] = 1;
          } else if (num_neighbors > 2) {
            next_board[x][y] = 0;
          }
        } else {
          if (num_neighbors == 3) {
            next_board[x][y] = 1;
          }
        }
      }
    }

    // Copy the next generation of cells to the board
    for (int x = 0; x < WIDTH; x++) {
      for (int y = 0; y < HEIGHT; y++) {
        board[x][y] = next_board[x][y];
      }
    }

    // Display the board
    for (int x = 0; x < WIDTH; x++) {
      for (int y = 0; y < HEIGHT; y++) {
        printf("%d ", board[x][y]);
      }
      printf("\n");
    }

  }

  return 0;
}