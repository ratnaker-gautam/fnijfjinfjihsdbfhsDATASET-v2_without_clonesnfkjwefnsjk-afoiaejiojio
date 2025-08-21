//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Define the grid as a 2D array
int grid[WIDTH][HEIGHT];

// Function to draw the grid
void drawGrid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf(" %d", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to update the grid
void updateGrid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      // If the cell is alive and has two or three alive neighbors, leave it alive
      if (grid[i][j] == 1 && (grid[i][j-1] == 1 || grid[i][j+1] == 1 || grid[i-1][j] == 1 || grid[i+1][j] == 1) ) {
        grid[i][j] = 1;
      }
      // If the cell is alive and has less than two alive neighbors, die
      else if (grid[i][j] == 1 && grid[i][j-1] == 0 && grid[i][j+1] == 0 && grid[i-1][j] == 0 && grid[i+1][j] == 0) {
        grid[i][j] = 0;
      }
      // If the cell is dead and has three alive neighbors, come to life
      else if (grid[i][j] == 0 && grid[i][j-1] == 1 && grid[i][j+1] == 1 && grid[i-1][j] == 1 && grid[i+1][j] == 1) {
        grid[i][j] = 1;
      }
      // Otherwise, do nothing
      else {
        grid[i][j] = 0;
      }
    }
  }
}

// Main function
int main() {
  // Initialize the grid with random values
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = (rand() % 2) + 1;
    }
  }

  // Draw the initial grid
  drawGrid();

  // Update the grid for 100 generations
  for (int i = 0; i < 100; i++) {
    updateGrid();
  }

  // Draw the final grid
  drawGrid();

  return 0;
}