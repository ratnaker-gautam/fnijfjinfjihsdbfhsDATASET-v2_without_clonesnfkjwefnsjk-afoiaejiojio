//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_POP 200
#define MAX_GENERATIONS 100

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a 2D array to store the population
  int population[MAX_POP][MAX_GENERATIONS];

  // Initialize the population
  for (int i = 0; i < MAX_POP; i++) {
    for (int j = 0; j < MAX_GENERATIONS; j++) {
      population[i][j] = rand() % 2;
    }
  }

  // Simulate the game of life
  for (int generation = 0; generation < MAX_GENERATIONS; generation++) {
    // Calculate the number of survivors
    int survivors = 0;
    for (int i = 0; i < MAX_POP; i++) {
      int num_neighbors = 0;
      for (int j = -1; j <= 1; j++) {
        for (int k = -1; k <= 1; k++) {
          if (population[i][generation - 1] && population[i + j][generation - 1] && population[i + k][generation - 1]) {
            num_neighbors++;
          }
        }
      }
      if (num_neighbors >= 2) {
        survivors++;
      }
    }

    // Update the population
    for (int i = 0; i < MAX_POP; i++) {
      for (int j = 0; j < MAX_GENERATIONS; j++) {
        if (population[i][generation] && survivors > 0) {
          population[i][j] = 1;
        } else {
          population[i][j] = 0;
        }
      }
    }
  }

  // Print the final population
  for (int i = 0; i < MAX_POP; i++) {
    for (int j = 0; j < MAX_GENERATIONS; j++) {
      printf("%d ", population[i][j]);
    }
    printf("\n");
  }

  return 0;
}