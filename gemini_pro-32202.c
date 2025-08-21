//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WORLD_SIZE 100
#define NUM_GENERATIONS 100

// Define the possible states of a cell
typedef enum {
  DEAD,
  ALIVE
} cell_state;

// Create a world of cells
cell_state world[WORLD_SIZE][WORLD_SIZE];

// Initialize the world with random values
void init_world() {
  for (int i = 0; i < WORLD_SIZE; i++) {
    for (int j = 0; j < WORLD_SIZE; j++) {
      world[i][j] = rand() % 2 == 0 ? DEAD : ALIVE;
    }
  }
}

// Count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int neighbor_x = x + i;
      int neighbor_y = y + j;
      if (neighbor_x < 0 || neighbor_x >= WORLD_SIZE || neighbor_y < 0 ||
          neighbor_y >= WORLD_SIZE) {
        continue;
      }
      if (world[neighbor_x][neighbor_y] == ALIVE) {
        count++;
      }
    }
  }
  return count;
}

// Update the state of a cell based on the number of alive neighbors
void update_cell(int x, int y) {
  int num_neighbors = count_neighbors(x, y);
  if (world[x][y] == ALIVE) {
    if (num_neighbors < 2 || num_neighbors > 3) {
      world[x][y] = DEAD;
    }
  } else {
    if (num_neighbors == 3) {
      world[x][y] = ALIVE;
    }
  }
}

// Print the world to the console
void print_world() {
  for (int i = 0; i < WORLD_SIZE; i++) {
    for (int j = 0; j < WORLD_SIZE; j++) {
      printf(world[i][j] == ALIVE ? "O" : " ");
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the world
  init_world();

  // Run the simulation for NUM_GENERATIONS generations
  for (int i = 0; i < NUM_GENERATIONS; i++) {
    // Update the state of each cell
    for (int j = 0; j < WORLD_SIZE; j++) {
      for (int k = 0; k < WORLD_SIZE; k++) {
        update_cell(j, k);
      }
    }

    // Print the world to the console
    print_world();

    // Pause for a brief period to allow the user to see the changes
    usleep(100000);
  }

  return 0;
}