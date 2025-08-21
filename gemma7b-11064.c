//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 20
#define MAX_HEIGHT 15

// Global variables
int map[MAX_WIDTH][MAX_HEIGHT];
int num_alive = 0;

void simulate_percolation(int rounds) {
  // Randomly kill cells
  for (int r = 0; r < rounds; r++) {
    for (int x = 0; x < MAX_WIDTH; x++) {
      for (int y = 0; y < MAX_HEIGHT; y++) {
        if (map[x][y] == 1 && rand() % 5 == 0) {
          map[x][y] = 0;
          num_alive--;
        }
      }
    }
  }

  // Check if any cells have survived
  for (int x = 0; x < MAX_WIDTH; x++) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
      if (map[x][y] == 1) {
        num_alive++;
      }
    }
  }
}

int main() {
  // Initialize the map
  for (int x = 0; x < MAX_WIDTH; x++) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
      map[x][y] = 0;
    }
  }

  // Create a random number of alive cells
  num_alive = rand() % 100;
  for (int x = 0; x < MAX_WIDTH; x++) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
      if (rand() % num_alive == 0) {
        map[x][y] = 1;
      }
    }
  }

  // Simulate the percolation process
  simulate_percolation(100);

  // Print the results
  printf("Number of surviving cells: %d\n", num_alive);

  return 0;
}