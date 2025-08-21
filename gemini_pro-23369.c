//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: relaxed
// Game of Life in a torus-shaped world
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 80
#define HEIGHT 24

// The world is represented as a 2D array of cells
int world[HEIGHT][WIDTH];

// Initialize the world with random cells
void init_world() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      world[i][j] = rand() % 2;
    }
  }
}

// Count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      // Wrap around the edges of the world
      int nx = (x + i + WIDTH) % WIDTH;
      int ny = (y + j + HEIGHT) % HEIGHT;
      count += world[ny][nx];
    }
  }
  // Subtract the cell itself from the count
  count -= world[y][x];
  return count;
}

// Update the world according to the rules of the Game of Life
void update_world() {
  int new_world[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int n = count_neighbors(i, j);
      // A cell with fewer than 2 living neighbors dies
      if (n < 2) {
        new_world[i][j] = 0;
      }
      // A cell with exactly 2 or 3 living neighbors survives
      else if (n == 2 || n == 3) {
        new_world[i][j] = world[i][j];
      }
      // A cell with more than 3 living neighbors dies
      else if (n > 3) {
        new_world[i][j] = 0;
      }
      // A dead cell with exactly 3 living neighbors is born
      else if (n == 3) {
        new_world[i][j] = 1;
      }
    }
  }
  // Copy the new world into the old world
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      world[i][j] = new_world[i][j];
    }
  }
}

// Print the world to the console
void print_world() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf(world[i][j] ? "O" : " ");
    }
    printf("\n");
  }
}

int main() {
  // Initialize the world
  init_world();

  // Run the simulation for 100 generations
  for (int i = 0; i < 100; i++) {
    // Update the world
    update_world();

    // Print the world to the console
    print_world();

    // Wait for 1 second
    sleep(1);
  }

  return 0;
}