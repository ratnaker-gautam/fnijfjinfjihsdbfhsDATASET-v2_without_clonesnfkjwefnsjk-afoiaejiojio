//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Define the grid size
#define GRID_SIZE 10

// Define the number of lives
#define NUM_LIVES 100

// Define the game of life rules
#define ALIVE 1
#define DEAD 0

// Define the grid
int grid[GRID_SIZE][GRID_SIZE];

// Define the current generation
int current_generation = 0;

// Define the next generation
int next_generation[GRID_SIZE][GRID_SIZE];

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j] == ALIVE) {
        printf("O");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

// Function to apply the game of life rules
void apply_rules() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Check if the cell is alive and has two or three alive neighbors
      if (grid[i][j] == ALIVE &&
          (grid[i][j - 1] == ALIVE || grid[i][j + 1] == ALIVE ||
           grid[i - 1][j] == ALIVE || grid[i + 1][j] == ALIVE)) {
        next_generation[i][j] = ALIVE;
      } else {
        next_generation[i][j] = DEAD;
      }
    }
  }
}

int main() {
  // Initialize the grid with random values
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
    }
  }

  // Print the initial grid
  print_grid();

  // Apply the game of life rules for the initial generation
  apply_rules();

  // Increment the generation counter
  current_generation++;

  // Print the new grid
  print_grid();

  // Continue applying the game of life rules until the desired number of generations
  // is reached or the grid is filled with dead cells
  while (current_generation < 100 &&
         !(grid[0][0] == DEAD && grid[GRID_SIZE - 1][GRID_SIZE - 1] == DEAD)) {
    apply_rules();
    current_generation++;
    print_grid();
  }

  return 0;
}