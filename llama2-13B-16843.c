//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

// Define the probability distribution for the game of life
double probability[10] = {0.2, 0.3, 0.2, 0.1, 0.2, 0.3, 0.1, 0.1, 0.05};

// Define the game of life rules
void game_of_life(int grid[WIDTH][HEIGHT]) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      // Calculate the current state of the cell
      int state = grid[i][j];
      int alive = (state == 1);
      
      // Calculate the number of alive neighbors
      int neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 || l == 0) continue;
          if (grid[i + k][j + l] == 1) neighbors++;
        }
      }
      
      // Apply the rules
      if (alive && neighbors < 2) {
        // Die of loneliness
        grid[i][j] = 0;
      } else if (!alive && neighbors >= 3) {
        // Reproduce
        grid[i][j] = 1;
      } else {
        // Stay the same
        grid[i][j] = state;
      }
    }
  }
}

// Define the main function
int main() {
  // Initialize the grid
  int grid[WIDTH][HEIGHT] = { };
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = (rand() % 2) ? 1 : 0;
    }
  }
  
  // Run the game of life for 100 generations
  for (int i = 0; i < 100; i++) {
    game_of_life(grid);
  }
  
  // Print the final state of the grid
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
  
  return 0;
}