//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Size of the world
#define WIDTH 80
#define HEIGHT 25

// Number of generations to simulate
#define GENERATIONS 100

// Probability of a cell being alive at the start
#define PROBABILITY 0.5

// Representation of a cell
typedef enum {
  DEAD,
  ALIVE
} Cell;

// The world
Cell world[WIDTH][HEIGHT];

// Function to initialize the world
void initialize_world() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      world[i][j] = (rand() / (RAND_MAX + 1.0)) < PROBABILITY ? ALIVE : DEAD;
    }
  }
}

// Function to print the world
void print_world() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", world[i][j] == ALIVE ? '#' : '.');
    }
    printf("\n");
  }
}

// Function to count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      // Skip the cell itself
      if (i == 0 && j == 0) continue;

      // Wrap around the edges of the world
      int nx = (x + i + WIDTH) % WIDTH;
      int ny = (y + j + HEIGHT) % HEIGHT;

      // Count the living neighbor
      if (world[nx][ny] == ALIVE) count++;
    }
  }
  return count;
}

// Function to update the world to the next generation
void update_world() {
  // Create a temporary world to avoid overwriting the current world
  Cell next_world[WIDTH][HEIGHT];

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      // Count the number of living neighbors
      int neighbors = count_neighbors(i, j);

      // Apply the rules of the Game of Life
      if (world[i][j] == ALIVE) {
        next_world[i][j] = neighbors == 2 || neighbors == 3 ? ALIVE : DEAD;
      } else {
        next_world[i][j] = neighbors == 3 ? ALIVE : DEAD;
      }
    }
  }

  // Copy the temporary world to the current world
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      world[i][j] = next_world[i][j];
    }
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the world
  initialize_world();

  // Print the initial world
  print_world();

  // Update the world for the specified number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    update_world();
    printf("\nGeneration %d\n", i + 1);
    print_world();
  }

  return 0;
}