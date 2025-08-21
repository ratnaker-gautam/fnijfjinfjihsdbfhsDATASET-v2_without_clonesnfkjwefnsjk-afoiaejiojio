//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define SIZE 100

int main() {
  int grid[SIZE][SIZE];
  int cars[SIZE][SIZE];
  int time = 0;

  // Initialize the grid
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      grid[i][j] = 0;
      cars[i][j] = 0;
    }
  }

  // Place cars on the grid
  for (int i = 0; i <100; i++) {
    int x = rand() % SIZE;
    int y = rand() % SIZE;
    cars[x][y] = 1;
  }

  // Simulate traffic flow
  while (time < 1000) {
    // Move cars
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        if (cars[i][j] == 1) {
          int direction = rand() % 4;
          switch (direction) {
            case 0: // Up
              if (i > 0 && grid[i - 1][j] == 0) {
                cars[i - 1][j] = 1;
                cars[i][j] = 0;
              }
              break;
            case 1: // Down
              if (i < SIZE - 1 && grid[i + 1][j] == 0) {
                cars[i + 1][j] = 1;
                cars[i][j] = 0;
              }
              break;
            case 2: // Left
              if (j > 0 && grid[i][j - 1] == 0) {
                cars[i][j - 1] = 1;
                cars[i][j] = 0;
              }
              break;
            case 3: // Right
              if (j < SIZE - 1 && grid[i][j + 1] == 0) {
                cars[i][j + 1] = 1;
                cars[i][j] = 0;
              }
              break;
          }
        }
      }
    }

    // Update the grid
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        if (cars[i][j] == 1) {
          grid[i][j] = 1;
        } else {
          grid[i][j] = 0;
        }
      }
    }

    // Print the grid
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        printf("%d ", grid[i][j]);
      }
      printf("\n");
    }

    time++;
  }

  return 0;
}