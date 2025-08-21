//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Universe size
#define SIZE 20

// Probability of cell being alive
#define PROBABILITY 0.5

// Number of iterations
#define ITERATIONS 100

// Array to store the universe
int universe[SIZE][SIZE];

// Function to initialize the universe
void initialize() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      universe[i][j] = (rand() < RAND_MAX * PROBABILITY) ? 1 : 0;
    }
  }
}

// Function to print the universe
void print() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", universe[i][j]);
    }
    printf("\n");
  }
}

// Function to update the universe
void update() {
  int newUniverse[SIZE][SIZE];

  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      int count = 0;

      // Count the number of living neighbors
      for (int k = i - 1; k <= i + 1; k++) {
        for (int l = j - 1; l <= j + 1; l++) {
          if (k >= 0 && k < SIZE && l >= 0 && l < SIZE && universe[k][l] == 1) {
            count++;
          }
        }
      }

      // Apply the rules of the Game of Life
      if (universe[i][j] == 1) {
        if (count < 2 || count > 3) {
          newUniverse[i][j] = 0;
        } else {
          newUniverse[i][j] = 1;
        }
      } else {
        if (count == 3) {
          newUniverse[i][j] = 1;
        } else {
          newUniverse[i][j] = 0;
        }
      }
    }
  }

  // Copy the new universe to the old universe
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      universe[i][j] = newUniverse[i][j];
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the universe
  initialize();

  // Print the universe
  print();

  // Update the universe for a number of iterations
  for (int i = 0; i < ITERATIONS; i++) {
    update();
    print();
  }

  return 0;
}